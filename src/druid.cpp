#include "druid.h"
#include "squirrel.h"
#include "orc.h"
#include "print_guard.h"
#include <iostream>

Druid::Druid(int x, int y, const std::string& name) 
    : NPC(Type::Druid, x, y, name) {}

Druid::Druid(std::istream &is) : NPC(Type::Druid, is) {}

bool Druid::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Druid>(shared_from_this()));
}

bool Druid::fight(std::shared_ptr<Squirrel> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

bool Druid::fight(std::shared_ptr<Orc> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

bool Druid::fight(std::shared_ptr<Druid> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

void Druid::print() {
    PrintGuard() << "Друид '" << name << "' [" 
                 << get_x() << "," << get_y() << "]" 
                 << (is_alive() ? " жив" : " мертв") << "\n";
}

void Druid::save(std::ostream &os) {
    os << static_cast<int>(Type::Druid) << " ";
    NPC::save(os);
}