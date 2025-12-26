#pragma once
#include "npc.h"
#include "print_guard.h"
#include <fstream>

class ConsoleObserver : public IFightObserver {
public:
    void on_fight(const std::shared_ptr<NPC> attacker, 
                 const std::shared_ptr<NPC> defender, 
                 bool win) override {
        if (win) {
            PrintGuard() << attacker->get_name() << " убил " 
                        << defender->get_name() << "\n";
        }
    }
};

class FileObserver : public IFightObserver {
    std::ofstream log_file;
    std::mutex file_mutex;
public:
    FileObserver() { 
        log_file.open("log.txt", std::ios::app); 
    }
    ~FileObserver() { 
        if (log_file.is_open()) log_file.close(); 
    }
    
    void on_fight(const std::shared_ptr<NPC> attacker, 
                 const std::shared_ptr<NPC> defender, 
                 bool win) override {
        if (win) {
            std::lock_guard<std::mutex> lock(file_mutex);
            if (log_file.is_open()) {
                log_file << attacker->get_name() << " убил " 
                        << defender->get_name() << "\n";
            }
        }
    }
};