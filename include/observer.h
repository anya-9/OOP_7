#pragma once
#include "npc.h"
#include <fstream>  

class ConsoleObserver : public IFightObserver {
private: 
    ConsoleObserver() = default;
public:
    static std::shared_ptr<IFightObserver> get() {
        static ConsoleObserver instance;
        return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver*) {});
    }
    
    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) override;
};
   
class FileObserver : public IFightObserver {
private:   
    std::ofstream log_file;
    
    FileObserver() : log_file("log.txt", std::ios::app) {}
 
public:
    static std::shared_ptr<IFightObserver> get() {
        static FileObserver instance;
        return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver*) {});  
    }
    
    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) override;
};