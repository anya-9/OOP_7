#include "dragon.h"
#include "knight.h"
#include "toad.h"

Dragon::Dragon(const std::string& name, int x, int y) : NPC(DragonType, name, x, y) {}
Dragon::Dragon(std::istream &is) : NPC(DragonType, is) {}

void Dragon::print() {
    std::cout << "dragon '" << name << "': " << *this << '\n'; 
}

void Dragon::save(std::ostream &os) {
    os << DragonType << '\n';
    NPC::save(os);  
}

bool Dragon::accept(std::shared_ptr<NPC> visitor) {
    return visitor->visit(std::static_pointer_cast<Dragon>(shared_from_this()));
}

bool Dragon::visit(std::shared_ptr<Dragon> other) {
    fight_notify(other, false);
    return false;
}

bool Dragon::visit(std::shared_ptr<Knight> other) {
    fight_notify(other, true);
    return true;
}

bool Dragon::visit(std::shared_ptr<Toad> other) {
    fight_notify(other, false);
    return false;
}
