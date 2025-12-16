#include "observer.h"
#include <memory>

void ConsoleObserver::on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) {
    if (win) {
        std::cout << "\nMurder ------\n";
        attacker->print();
        defender->print();
    }  
} 

void FileObserver::on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) {
    if (win && log_file.is_open()) {
        log_file << "Murder:\n";
        log_file << "attacker: type=" << attacker->type << " x=" << attacker->x << " y=" << attacker->y << "\n";
        log_file << "defender: type=" << defender->type << " x=" << defender->x << " y=" << defender->y << "\n\n";
    }
}  