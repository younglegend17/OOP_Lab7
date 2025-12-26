#pragma once
#include "npc.h"

class Druid : public NPC {
public:
    Druid(int x, int y, const std::string& name);
    Druid(std::istream &is);
    
    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Squirrel> other) override;
    bool fight(std::shared_ptr<Orc> other) override;
    bool fight(std::shared_ptr<Druid> other) override;
    
    int get_move_distance() const override { return 10; }
    int get_kill_distance() const override { return 10; }
    
    void print() override;
    void save(std::ostream &os) override;
};