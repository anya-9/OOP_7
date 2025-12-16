#include "knight.h"
#include "dragon.h"
#include "toad.h"

Knight::Knight(const std::string& name, int x, int y) : NPC(KnightType, name, x, y) {}
Knight::Knight(std::istream &is) : NPC(KnightType, is) {}

void Knight::print() {
    std::cout << "knight '" << name << "': " << *this << '\n'; 
}

void Knight::save(std::ostream &os) {
    os << KnightType << '\n';
    NPC::save(os);  
}

bool Knight::accept(std::shared_ptr<NPC> visitor) {
    return visitor->visit(std::static_pointer_cast<Knight>(shared_from_this()));
}

bool Knight::visit(std::shared_ptr<Knight> other) {
    fight_notify(other, false);
    return false;
}

bool Knight::visit(std::shared_ptr<Dragon> other) {
    fight_notify(other, true);
    return true;
}

bool Knight::visit(std::shared_ptr<Toad> other) {
    fight_notify(other, false);
    return false;
}
