#include "factory.h"
#include "dragon.h"
#include "knight.h"
#include "toad.h"
#include "observer.h"
#include <memory>
#include <ostream>
#include <iostream>
#include <mutex>

std::mutex factory_mutex;

std::shared_ptr<NPC> factory(std::istream &is) {
    int type = 0;
    if (!(is >> type)) return nullptr;
    is.ignore();

    std::shared_ptr<NPC> result;   
    switch (type) {  
        case DragonType:
            result = std::make_shared<Dragon>(is);
            break;
        case KnightType:
            result = std::make_shared<Knight>(is);
            break;
        case ToadType:
            result = std::make_shared<Toad>(is);
            break;
        default:
            return nullptr;
    }

    if (result) {
        result->subscribe(ConsoleObserver::get());
        result->subscribe(FileObserver::get());
    }
    return result;       
}

std::shared_ptr<NPC> factory(NpcType type, const std::string& name, int x, int y) {
    std::shared_ptr<NPC> result;
    switch (type) {
        case DragonType:
            result = std::make_shared<Dragon>(name, x, y);
            break;
        case KnightType:
            result = std::make_shared<Knight>(name, x, y);
            break;
        case ToadType:
            result = std::make_shared<Toad>(name, x, y);
            break;
        default:
            break;
    }

    if (result) {  
        result->subscribe(ConsoleObserver::get());
        result->subscribe(FileObserver::get());
    }
    return result;       
}

void save(const set_t &array, const std::string &filename) {
    std::ofstream fs(filename);
    fs << array.size() << '\n';
    for (const auto &n : array) {
        n->save(fs);
    }
}

set_t load(const std::string &filename) {
    set_t result;
    std::ifstream is(filename);
    if (!is.is_open()) {
        std::cout << "Can not open file: " << filename << '\n';
        return result;
    }

    size_t count;
    is >> count;
    for (size_t i = 0; i < count; ++i) {
        auto npc = factory(is);
        if (npc) {
            result.insert(npc);
        }
    }
    return result;
}

std::ostream &operator<<(std::ostream &os, const set_t &array) {
    std::lock_guard<std::mutex> lock(factory_mutex);
    for (const auto &n : array) {
        n->print();    
    }
    return os;
}

set_t fight(const set_t &array, size_t distance) {
    set_t dead_list;

    for (const auto &attacker : array) {
        for (const auto &defender : array) {
            if (attacker != defender && attacker->is_close(defender, distance)) {
                bool success = defender->accept(attacker);
                if (success) {
                    dead_list.insert(defender);
                }
            }  
        }
    }
    return dead_list;
}