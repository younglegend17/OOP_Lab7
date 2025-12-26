#include "squirrel.h"
#include "orc.h"
#include "druid.h"
#include "print_guard.h"
#include <iostream>

Squirrel::Squirrel(int x, int y, const std::string& name) 
    : NPC(Type::Squirrel, x, y, name) {}

Squirrel::Squirrel(std::istream &is) : NPC(Type::Squirrel, is) {}

bool Squirrel::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Squirrel>(shared_from_this()));
}

bool Squirrel::fight(std::shared_ptr<Squirrel> other) {
    // Белка с белкой не дерутся
    fight_notify(other, false);
    return false;
}

bool Squirrel::fight(std::shared_ptr<Orc> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

bool Squirrel::fight(std::shared_ptr<Druid> other) {
    if (fight_with_dice(other)) {
        fight_notify(other, true);
        return true;
    }
    fight_notify(other, false);
    return false;
}

void Squirrel::print() {
    PrintGuard() << "Белка '" << name << "' [" 
                 << get_x() << "," << get_y() << "]" 
                 << (is_alive() ? " жива" : " мертва") << "\n";
}

void Squirrel::save(std::ostream &os) {
    os << static_cast<int>(Type::Squirrel) << " ";
    NPC::save(os);
}