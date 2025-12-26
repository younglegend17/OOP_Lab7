#include "orc.h"
#include "squirrel.h"
#include "druid.h"
#include "print_guard.h"
#include <iostream>

Orc::Orc(int x, int y, const std::string& name) 
    : NPC(Type::Orc, x, y, name) {}

Orc::Orc(std::istream &is) : NPC(Type::Orc, is) {}

bool Orc::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Orc>(shared_from_this()));
}

bool Orc::fight(std::shared_ptr<Squirrel> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

bool Orc::fight(std::shared_ptr<Orc> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

bool Orc::fight(std::shared_ptr<Druid> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

void Orc::print() {
    PrintGuard() << "Орк '" << name << "' [" 
                 << get_x() << "," << get_y() << "]" 
                 << (is_alive() ? " жив" : " мертв") << "\n";
}

void Orc::save(std::ostream &os) {
    os << static_cast<int>(Type::Orc) << " ";
    NPC::save(os);
}