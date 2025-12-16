#include "npc.h"
#include "dragon.h"
#include "knight.h"
#include "toad.h"
#include <memory>
#include <ostream>
#include <string>

NPC::NPC(NpcType t, const std::string& _name, int _x, int _y) :type(t), name(_name), x(_x), y(_y) {}

NPC::NPC(NpcType t, std::istream &is) : type(t) {
    std::getline(is, name);   
    is >> x >> y;   
    is.ignore();
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers) {
        o->on_fight(shared_from_this(), defender, win);
    }
}

bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto [other_x, other_y] = other->position();

    long dx = x - other_x;
    long dy = y - other_y;
    return (dx * dx + dy * dy) <= static_cast<long>(distance) * distance;
}

void NPC::move(int shift_x, int shift_y, int max_x, int max_y) {
    std::lock_guard<std::mutex> lock(mtx);

    if (!alive) return;

    int new_x = x + shift_x;
    int new_y = y + shift_y;
      
    if (new_x < 0) new_x = 0;
    if (new_x >= max_x) new_x = max_x - 1;    
    if (new_y < 0) new_y = 0;
    if (new_y >= max_y) new_y = max_y - 1;
 
    x = new_x;
    y = new_y;
}

bool NPC::is_alive() const {
    return alive;  
}

void NPC::must_die() {
    alive = false;   
} 

NpcType NPC::get_type() const {
    return type;  
} 

std::pair<int, int> NPC::position() const {
    std::lock_guard<std::mutex> lock(mtx);
    return {x, y};  
}  

void NPC::save(std::ostream &os) {
    std::lock_guard<std::mutex> lock(mtx);
    os << name << '\n' << x << '\n' << y << '\n';  
}

std::ostream &operator<<(std::ostream &os, const NPC &npc) { 
    std::lock_guard<std::mutex> lock(npc.mtx);
    os << "{ x:" << npc.x << ", y:" << npc.y << " }";
    return os;
}