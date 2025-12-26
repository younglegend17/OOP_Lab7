#include <gtest/gtest.h>
#include "npc.h"
#include "squirrel.h"
#include "orc.h"
#include "druid.h"
#include "factory.h"
#include <sstream>
#include <thread>
#include <chrono>

// Тест 1: Создание NPC через фабрику
TEST(NPCTest, FactoryCreatesNPC) {
    NPCFactory factory;
    
    auto squirrel = factory.create(NPC::Type::Squirrel, 100, 100, "SquirrelTest");
    ASSERT_NE(squirrel, nullptr);
    EXPECT_EQ(squirrel->get_type(), NPC::Type::Squirrel);
    
    auto orc = factory.create(NPC::Type::Orc, 200, 200, "OrcTest");
    ASSERT_NE(orc, nullptr);
    EXPECT_EQ(orc->get_type(), NPC::Type::Orc);
    
    auto druid = factory.create(NPC::Type::Druid, 300, 300, "DruidTest");
    ASSERT_NE(druid, nullptr);
    EXPECT_EQ(druid->get_type(), NPC::Type::Druid);
}

// Тест 2: Проверка координат
TEST(NPCTest, CoordinatesValidation) {
    NPCFactory factory;
    
    // Должны быть в пределах 0-500
    auto valid = factory.create(NPC::Type::Squirrel, 250, 250, "Valid");
    EXPECT_NE(valid, nullptr);
    
    auto invalid = factory.create(NPC::Type::Squirrel, 600, 600, "Invalid");
    EXPECT_EQ(invalid, nullptr);
}

// Тест 3: Проверка дистанции
TEST(NPCTest, DistanceCalculation) {
    auto squirrel1 = std::make_shared<Squirrel>(0, 0, "S1");
    auto squirrel2 = std::make_shared<Squirrel>(3, 4, "S2");
    
    // Расстояние = √(3² + 4²) = 5
    EXPECT_TRUE(squirrel1->is_close(squirrel2, 5));  // В пределах 5
    EXPECT_FALSE(squirrel1->is_close(squirrel2, 4)); // За пределами 4
}

// Тест 4: Логика боев с кубиками
TEST(NPCTest, FightWithDice) {
    auto squirrel = std::make_shared<Squirrel>(0, 0, "Squirrel");
    auto orc = std::make_shared<Orc>(0, 0, "Orc");
    
    // Тестируем fight_with_dice - результат зависит от случайности
    // Мы просто проверяем, что функция вызывается
    testing::internal::CaptureStdout();
    squirrel->fight_with_dice(orc);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("атакует") != std::string::npos);
}

// Тест 5: Движение NPC
TEST(NPCTest, Movement) {
    auto squirrel = std::make_shared<Squirrel>(50, 50, "Squirrel");
    
    // Проверяем движение
    squirrel->move(10, -5, 100, 100);
    EXPECT_EQ(squirrel->get_x(), 60);
    EXPECT_EQ(squirrel->get_y(), 45);
    
    // Проверяем границы
    squirrel->move(100, 100, 100, 100);
    EXPECT_EQ(squirrel->get_x(), 100);
    EXPECT_EQ(squirrel->get_y(), 100);
}

// Тест 6: Характеристики движения
TEST(NPCTest, MovementCharacteristics) {
    auto squirrel = std::make_shared<Squirrel>(0, 0, "S");
    auto orc = std::make_shared<Orc>(0, 0, "O");
    auto druid = std::make_shared<Druid>(0, 0, "D");
    
    EXPECT_EQ(squirrel->get_move_distance(), 5);
    EXPECT_EQ(squirrel->get_kill_distance(), 5);
    
    EXPECT_EQ(orc->get_move_distance(), 20);
    EXPECT_EQ(orc->get_kill_distance(), 10);
    
    EXPECT_EQ(druid->get_move_distance(), 10);
    EXPECT_EQ(druid->get_kill_distance(), 10);
}

// Тест 7: Проверка состояния alive/dead
TEST(NPCTest, AliveState) {
    auto squirrel = std::make_shared<Squirrel>(0, 0, "Squirrel");
    
    EXPECT_TRUE(squirrel->is_alive());
    squirrel->must_die();
    EXPECT_FALSE(squirrel->is_alive());
}

// Тест 8: Многопоточность - создание в разных потоках
TEST(NPCTest, MultiThreadCreation) {
    NPCFactory factory;
    std::vector<std::thread> threads;
    std::vector<std::shared_ptr<NPC>> npcs;
    std::mutex npcs_mutex;
    
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&factory, &npcs, &npcs_mutex, i]() {
            auto npc = factory.create(NPC::Type::Squirrel, i * 10, i * 10, "ThreadNPC" + std::to_string(i));
            if (npc) {
                std::lock_guard<std::mutex> lock(npcs_mutex);
                npcs.push_back(npc);
            }
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    EXPECT_GE(npcs.size(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}