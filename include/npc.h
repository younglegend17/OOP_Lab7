#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <fstream>
#include <set>
#include <cmath>
#include <random>
#include <mutex>

class NPC : public std::enable_shared_from_this<NPC> {
public:
    enum class Type {
        Unknown = 0,
        Squirrel = 1,
        Orc = 2,
        Druid = 3
    };

protected:
    Type type;
    int x{0};
    int y{0};
    std::string name;
    bool alive{true};
    std::vector<std::shared_ptr<class IFightObserver>> observers;
    mutable std::mutex mtx;

public:
    NPC(Type t, int _x, int _y, const std::string& _name);
    NPC(Type t, std::istream &is);
    virtual ~NPC() = default;

    void subscribe(std::shared_ptr<class IFightObserver> observer);
    void fight_notify(const std::shared_ptr<NPC> defender, bool win);
    
    virtual bool accept(std::shared_ptr<NPC> attacker) = 0;
    
    virtual bool fight(std::shared_ptr<class Squirrel> other) = 0;
    virtual bool fight(std::shared_ptr<class Orc> other) = 0;
    virtual bool fight(std::shared_ptr<class Druid> other) = 0;
    
    virtual void print() = 0;
    virtual void save(std::ostream &os);
    
    bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;
    
    // Новые методы для многопоточности
    void move(int dx, int dy, int max_x, int max_y);
    std::pair<int, int> position() const;
    bool is_alive() const { 
        std::lock_guard<std::mutex> lock(mtx);
        return alive; 
    }
    
    void must_die() { 
        std::lock_guard<std::mutex> lock(mtx);
        alive = false; 
    }
    
    // Метод для боя с кубиками
    bool fight_with_dice(std::shared_ptr<NPC> defender);
    
    // Методы для получения характеристик движения
    virtual int get_move_distance() const = 0;
    virtual int get_kill_distance() const = 0;
    
    Type get_type() const { return type; }
    
    int get_x() const { 
        std::lock_guard<std::mutex> lock(mtx);
        return x; 
    }
    
    int get_y() const { 
        std::lock_guard<std::mutex> lock(mtx);
        return y; 
    }
    
    std::string get_name() const { return name; }
};

class Squirrel;
class Orc;
class Druid;

using set_t = std::set<std::shared_ptr<NPC>>;

struct IFightObserver {
    virtual void on_fight(const std::shared_ptr<NPC> attacker, 
                         const std::shared_ptr<NPC> defender, 
                         bool win) = 0;
    virtual ~IFightObserver() = default;
};