#include "toad.h"
#include "dragon.h"
#include "knight.h"

Toad::Toad(const std::string& name, int x, int y) : NPC(ToadType, name, x, y) {}
Toad::Toad(std::istream &is) : NPC(ToadType, is) {}

void Toad::print() {
    std::cout << "toad '" << name << "': " << *this << '\n'; 
}

void Toad::save(std::ostream &os) {
    os << ToadType << '\n';
    NPC::save(os);  
}

bool Toad::accept(std::shared_ptr<NPC> visitor) {
    return visitor->visit(std::static_pointer_cast<Toad>(shared_from_this()));
}

bool Toad::visit(std::shared_ptr<Dragon> other) {
    fight_notify(other, true);
    return true;
}

bool Toad::visit(std::shared_ptr<Knight> other) {
    fight_notify(other, true);
    return true;
}

bool Toad::visit(std::shared_ptr<Toad> other) {
    fight_notify(other, true);
    return true;
}
