#pragma once
#include <iostream>
#include <mutex>
#include <sstream>

struct PrintGuard : std::stringstream {
    ~PrintGuard() {
        static std::mutex mtx;
        std::lock_guard<std::mutex> lck(mtx);
        std::cout << this->str();
        std::cout.flush();
    }
};