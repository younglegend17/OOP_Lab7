#include "npc.h"
#include "factory.h"
#include "observers.h"
#include "event_loop.h"
#include "print_guard.h"
#include <iostream>
#include <fstream>
#include <random>
#include <thread>
#include <chrono>
#include <queue>
#include <shared_mutex>
#include <future>
#include <array>

#ifdef _WIN32
#include <windows.h>
#include <locale.h>
#endif

using namespace std::chrono_literals;

// Глобальные константы
const int MAX_X = 100;
const int MAX_Y = 100;
const int GRID_SIZE = 20;
const int TOTAL_NPCS = 50;
const int GAME_DURATION = 30;  // секунд
const int MOVEMENT_INTERVAL = 50;  // мс

// Глобальные переменные
std::shared_mutex npcs_mutex;
set_t npcs;
EventLoop event_loop;

// Класс для управления боями (функтор для потока)
class FightProcessor {
public:
    void operator()() {
        event_loop.process_events();
    }
};

// Функция движения NPC
void process_movement() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(MOVEMENT_INTERVAL));
        
        // Двигаем NPC
        std::shared_lock<std::shared_mutex> read_lock(npcs_mutex);
        for (const auto& npc : npcs) {
            if (!npc->is_alive()) continue;
            
            // Генерируем случайное движение
            std::uniform_int_distribution<> move_dist(
                -npc->get_move_distance(), 
                npc->get_move_distance()
            );
            
            int dx = move_dist(gen);
            int dy = move_dist(gen);
            npc->move(dx, dy, MAX_X, MAX_Y);
        }
        
        // Проверяем близость для боя
        std::vector<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> fights;
        for (const auto& attacker : npcs) {
            if (!attacker->is_alive()) continue;
            
            for (const auto& defender : npcs) {
                if (attacker == defender || !defender->is_alive()) continue;
                
                if (attacker->is_close(defender, attacker->get_kill_distance())) {
                    fights.emplace_back(attacker, defender);
                }
            }
        }
        read_lock.unlock();
        
        // Создаем события боя
        for (auto& [attacker, defender] : fights) {
            event_loop.send(EventCode::FightEvent, [attacker, defender]() {
                if (attacker->is_alive() && defender->is_alive()) {
                    if (defender->accept(attacker)) {
                        defender->must_die();
                    }
                }
            });
        }
    }
}

// Функция печати карты
// Функция печати карты
void print_map() {
    std::shared_lock<std::shared_mutex> lock(npcs_mutex);
    
    int step_x = MAX_X / GRID_SIZE;
    int step_y = MAX_Y / GRID_SIZE;
    
    // Инициализируем все ячейки пробелами
    std::vector<char> grid(GRID_SIZE * GRID_SIZE, ' ');
    std::array<int, 3> alive_counts{0, 0, 0}; // Белки, Орки, Друиды
    
    for (const auto& npc : npcs) {
        if (!npc->is_alive()) continue;
        
        auto [x, y] = npc->position();
        int i = x / step_x;
        int j = y / step_y;
        
        // Проверяем границы
        if (i >= GRID_SIZE) i = GRID_SIZE - 1;
        if (i < 0) i = 0;
        if (j >= GRID_SIZE) j = GRID_SIZE - 1;
        if (j < 0) j = 0;
        
        char symbol = ' ';
        switch (npc->get_type()) {
            case NPC::Type::Squirrel:
                symbol = 'B';
                alive_counts[0]++;
                break;
            case NPC::Type::Orc:
                symbol = 'O';
                alive_counts[1]++;
                break;
            case NPC::Type::Druid:
                symbol = 'D';
                alive_counts[2]++;
                break;
            default:
                break;
        }
        
        if (symbol != ' ') {
            grid[i + j * GRID_SIZE] = symbol;
        }
    }
    
    // Печатаем статистику
    PrintGuard() << "\n=== СТАТИСТИКА ==="
                 << "\nБелки: " << alive_counts[0]
                 << " | Орки: " << alive_counts[1]
                 << " | Друиды: " << alive_counts[2]
                 << "\nВсего живых: " << (alive_counts[0] + alive_counts[1] + alive_counts[2])
                 << "\n=== КАРТА ===\n";
    
    // Печатаем сетку КОРРЕКТНО
    for (int j = 0; j < GRID_SIZE; ++j) {
        for (int i = 0; i < GRID_SIZE; ++i) {
            char c = grid[i + j * GRID_SIZE];
            // Правильно форматируем вывод
            PrintGuard() << "[";
            if (c != ' ') {
                PrintGuard() << c;
            } else {
                PrintGuard() << " ";
            }
            PrintGuard() << "]";
        }
        PrintGuard() << "\n";
    }
    PrintGuard() << "===============\n";
}

// Функция завершения игры
void end_game() {
    PrintGuard() << "\n=== ИГРА ОКОНЧЕНА ===\n"
                 << "Финальная статистика:\n";
    
    std::shared_lock<std::shared_mutex> lock(npcs_mutex);
    int total_alive = 0;
    std::array<int, 3> type_alive{0, 0, 0};
    
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            total_alive++;
            switch (npc->get_type()) {
                case NPC::Type::Squirrel: type_alive[0]++; break;
                case NPC::Type::Orc: type_alive[1]++; break;
                case NPC::Type::Druid: type_alive[2]++; break;
                default: break;
            }
        }
    }
    
    lock.unlock();
    
    PrintGuard() << "Всего NPC: " << npcs.size() << "\n"
                 << "Выживших: " << total_alive << "\n"
                 << "Погибших: " << (npcs.size() - total_alive) << "\n"
                 << "Выживших Белок: " << type_alive[0] << "\n"
                 << "Выживших Орков: " << type_alive[1] << "\n"
                 << "Выживших Друидов: " << type_alive[2] << "\n\n"
                 << "Список выживших:\n";
    
    lock.lock();
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            npc->print();
        }
    }
}

// Функция инициализации NPC
void initialize_npcs() {
    NPCFactory factory;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> coord_x(0, MAX_X);
    std::uniform_int_distribution<> coord_y(0, MAX_Y);
    std::uniform_int_distribution<> npc_type(1, 3);
    
    PrintGuard() << "Генерация " << TOTAL_NPCS << " NPC...\n";
    
    for (int i = 0; i < TOTAL_NPCS; ++i) {
        auto npc = factory.create(
            static_cast<NPC::Type>(npc_type(gen)),
            coord_x(gen),
            coord_y(gen)
        );
        if (npc) {
            std::lock_guard<std::shared_mutex> lock(npcs_mutex);
            npcs.insert(npc);
        }
    }
    
    PrintGuard() << "Сгенерировано " << npcs.size() << " NPC\n";
    PrintGuard() << "Игра длится " << GAME_DURATION << " секунд\n";
}

int main() {
    // Инициализация
    initialize_npcs();
    
    // Запускаем поток обработки событий (бои)
    std::thread fight_thread(FightProcessor{});
    
    // Запускаем поток движения
    std::thread movement_thread(process_movement);
    
    // Основной цикл - печать карты
    auto start_time = std::chrono::steady_clock::now();
    int seconds_elapsed = 0;
    
    while (seconds_elapsed < GAME_DURATION) {
        print_map();
        
        auto current_time = std::chrono::steady_clock::now();
        seconds_elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            current_time - start_time
        ).count();
        
        PrintGuard() << "Время: " << seconds_elapsed << " сек "
                     << "| Осталось: " << (GAME_DURATION - seconds_elapsed) << " сек\n";
        
        std::this_thread::sleep_for(1s);
    }
    
    // Останавливаем игру
    PrintGuard() << "\nВремя вышло! Завершение игры...\n";
    
    // Останавливаем потоки
    movement_thread.detach(); // Отцепляем, т.к. у него бесконечный цикл
    event_loop.stop();
    fight_thread.join();
    
    // Выводим финальную статистику
    end_game();
    
    return 0;
}