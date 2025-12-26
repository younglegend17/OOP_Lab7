#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <vector>
#include <atomic>
#include "print_guard.h"

enum class EventCode {
    FightEvent = 0,
    GameEnd = 1,
    StatsUpdate = 2
};

struct Event {
    EventCode code;
    std::function<void()> data;
};

class EventLoop {
private:
    std::queue<Event> event_queue;
    mutable std::mutex queue_mutex;
    std::condition_variable cv;
    std::atomic<bool> quit{false};
    
public:
    void send(EventCode code, std::function<void()> data) {
        std::lock_guard<std::mutex> lock(queue_mutex);
        event_queue.push({code, data});
        cv.notify_one();
    }
    
    void process_events() {
        while (!quit) {
            std::unique_lock<std::mutex> lock(queue_mutex);
            cv.wait(lock, [this]() { 
                return !event_queue.empty() || quit; 
            });
            
            if (quit) break;
            
            if (!event_queue.empty()) {
                auto event = event_queue.front();
                event_queue.pop();
                lock.unlock();
                
                try {
                    event.data();
                } catch (const std::exception& e) {
                    PrintGuard() << "Exception in event: " << e.what() << "\n";
                }
            }
        }
    }
    
    void stop() {
        quit = true;
        cv.notify_all();
    }
    
    size_t pending_events() const {
        std::lock_guard<std::mutex> lock(queue_mutex);
        return event_queue.size();
    }
};