#include "npc.h"
#include "print_guard.h"

NPC::NPC(Type t, int _x, int _y, const std::string& _name) 
    : type(t), x(_x), y(_y), name(_name) {}

NPC::NPC(Type t, std::istream &is) : type(t) {
    is >> x >> y >> name;
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers)
        o->on_fight(shared_from_this(), defender, win);
}

bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    if (!other->is_alive()) return false;
    
    auto [x1, y1] = position();
    auto [x2, y2] = other->position();
    
    double dx = x1 - x2;
    double dy = y1 - y2;
    return (dx * dx + dy * dy) <= (distance * distance);
}

void NPC::save(std::ostream &os) {
    std::lock_guard<std::mutex> lock(mtx);
    os << x << " " << y << " " << name;
}

void NPC::move(int dx, int dy, int max_x, int max_y) {
    std::lock_guard<std::mutex> lock(mtx);
    if (!alive) return;
    
    x += dx;
    y += dy;
    
    // Не выходим за границы карты
    if (x < 0) x = 0;
    if (x > max_x) x = max_x;
    if (y < 0) y = 0;
    if (y > max_y) y = max_y;
}

std::pair<int, int> NPC::position() const {
    std::lock_guard<std::mutex> lock(mtx);
    return {x, y};
}

bool NPC::fight_with_dice(std::shared_ptr<NPC> defender) {
    if (!is_alive() || !defender->is_alive()) return false;
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dice(1, 6);
    
    int attack_power = dice(gen);
    int defense_power = dice(gen);
    
    PrintGuard() << name << " атакует с силой " << attack_power 
                 << " против защиты " << defense_power 
                 << " от " << defender->get_name() << "\n";
    
    return attack_power > defense_power;
}