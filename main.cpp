#include "factory.h"
#include "npc.h"
#include "observer.h"
#include <ostream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <mutex>
#include <chrono>
#include <queue>
#include <array>
#include <optional>
#include <atomic>

using namespace std::chrono_literals;

const int MAX_X = 100;
const int MAX_Y = 100;
const int GAME_DURATION_SECONDS = 30;
const int NUM_INITIAL_NPC = 50;

std::mutex print_mutex;
std::atomic<bool> game_running{true};
std::atomic<int> game_time{0};

struct FightEvent {
    std::shared_ptr<NPC> attacker;
    std::shared_ptr<NPC> defender;
};  

int get_kill_distance(NpcType type) {
    switch (type) {
        case DragonType: 
            return 30;
        case KnightType:
            return 10;
        case ToadType:
            return 10;
        default:
            return 10;  
    }
}

int roll_dice() {
    return (rand() % 6) + 1;
}

class FightManager {
private:
    std::queue<FightEvent> events;
    std::mutex mtx;
    FightManager() = default;
  
public:  
    static FightManager& get() {
        static FightManager instance;
        return instance;
    }

    void add_event(FightEvent&& event) {
        std::lock_guard<std::mutex> lock(mtx);
        events.push(event);
    }

    void process_events(set_t& array) {
        while (game_running) {
            std::optional<FightEvent> event;

            {
                std::lock_guard<std::mutex> lock(mtx);
                if (!events.empty()) {
                    event = events.front();
                    events.pop();
                }
            }

            if (event) {
                if (event->attacker->is_alive() && event->defender->is_alive()) {
                    int kill_dist = get_kill_distance(event->attacker->get_type());
                    if (event->attacker->is_close(event->defender, kill_dist)) {
                        int attack_power = roll_dice();
                        int defense_power = roll_dice();
                        bool can_kill = event->defender->accept(event->attacker);
                        
                        if (can_kill && attack_power > defense_power) {
                            event->defender->must_die();

                            {
                                std::lock_guard<std::mutex> lock(print_mutex);
                                std::cout << "\nBattle! ";
                                event->attacker->print();
                                std::cout << " attacks ";
                                event->defender->print();
                                std::cout << " Attack: " << attack_power << " vs Defense: " << defense_power << " -> Defender killed!\n";
                            }
                        } else {
                            {
                                std::lock_guard<std::mutex> lock(print_mutex);
                                std::cout << "\nBattle! ";
                                event->attacker->print();
                                std::cout << " attacks ";
                                event->defender->print();
                                std::cout << " Attack: " << attack_power << " vs Defense: " << defense_power << " -> Defender survives!\n";
                            }
                        }
                    }
                }
            }

            std::this_thread::sleep_for(100ms);    
        } 
    } 
}; 

void move_npcs(set_t& array) {
    while (game_running) {
        for (auto& npc : array) {
            if (!npc->is_alive()) continue;

            int move_distance = 0; 
            int kill_distance = 0;

            switch (npc->get_type()) {
                case DragonType: 
                    move_distance = 50;
                    kill_distance = 30;
                    break;
                case KnightType: 
                    move_distance = 30;
                    kill_distance = 10;
                    break;
                case ToadType: 
                    move_distance = 1;
                    kill_distance = 10;
                    break;
                default:
                    move_distance = 10;
                    kill_distance = 10;
                    break;
            }

            int shift_x = (rand() % (2 * move_distance + 1)) - move_distance;
            int shift_y = (rand() % (2 * move_distance + 1)) - move_distance;

            npc->move(shift_x, shift_y, MAX_X, MAX_Y);  

            for (auto& other : array) {
                if (npc != other && other->is_alive()) {
                    if (npc->is_close(other, kill_distance)) { 
                        FightManager::get().add_event({npc, other});
                    }
                }
            }
        }
        std::this_thread::sleep_for(10ms);   
    }
} 

void display_map(const set_t& array) {
    const int grid = 20;
    const int step_x = MAX_X / grid;
    const int step_y = MAX_Y / grid;

    while (game_running) {
        std::array<char, grid * grid> fields{0};

        for (const auto& npc : array) { 
            auto [x, y] = npc->position();
            int i = x / step_x;
            int j = y / step_y;

            if (i >= 0 && i < grid && j >= 0 && j < grid) { 
                if (npc->is_alive()) {
                    switch (npc->get_type()) {
                        case DragonType:
                            fields[i + grid * j] = 'D';
                            break;
                        case KnightType:
                            fields[i + grid * j] = 'K';
                            break;
                        case ToadType:
                            fields[i + grid * j] = 'T';
                            break;
                        default:
                            fields[i + grid * j] = '?';
                            break;
                    }
                } else {
                    fields[i + grid * j] = '.';
                }
            }
        }

        {
            std::lock_guard<std::mutex> lock(print_mutex);
            std::cout << "\n--- GAME TIME: " << game_time << "s ---" << std::endl;

            for (int j = 0; j < grid; ++j) {
                for (int i = 0; i < grid; ++i) {
                    char c = fields[i + j * grid];
                    if (c != 0) {
                        std::cout << "[" << c << "]";
                    } else {
                        std::cout << "[ ]";
                    }
                }
                std::cout << std::endl;
            } 

            int alive_count = 0;
            for (const auto& npc : array) {
                if (npc->is_alive()) alive_count++;
            }

            std::cout << "\nAlive NPCs: " << alive_count << "/" << array.size() << std::endl;
            std::cout << "D-Dragon, K-Knight, T-Toad, .-Dead" << std::endl;
            std::cout << std::endl;
        }

        game_time++;
        std::this_thread::sleep_for(1s);

        if (game_time >= GAME_DURATION_SECONDS) {
            game_running = false;
        }
    }
}


int main() {
    set_t array;

    std::cout << "--- START ---" << std::endl;
    std::cout << "Creating " << NUM_INITIAL_NPC << " NPCs..." << std::endl;

    srand(time(nullptr));
    for (size_t i = 0; i < NUM_INITIAL_NPC; ++i) {
        NpcType type = NpcType(rand() % 3 + 1);
        int x = rand() % MAX_X;
        int y = rand() % MAX_Y;
        std::string name = "npc_" + std::to_string(i);

        array.insert(factory(type, name, x, y));
    }

    std::thread fight_thread([&array]() {
        FightManager::get().process_events(array);
    });

    std::thread move_thread([&array]() {
        move_npcs(array);
    });

    display_map(array);

    game_running = false;

    if (move_thread.joinable()) move_thread.join();
    if (fight_thread.joinable()) fight_thread.join();

    std::cout << "\n---- GAME OVER ---" << std::endl;
    std::cout << "Total game time: " << game_time << " seconds" << std::endl;

    int alive_count = 0;
    for (const auto& npc : array) {
        if (npc->is_alive()) alive_count++;
    }

    std::cout << "Survivors: " << alive_count << "/" << array.size() << "\n" << std::endl;
 
    if (alive_count > 0) {
        std::cout << "Survivor list:\n";
        int idx = 1;
        for (const auto& npc : array) {
            if (npc->is_alive()) {  
                std::cout << idx << ". ";
                idx++;
                npc->print();
            }
        }
    } else {
        std::cout << "All NPCs are dead!\n";
    }

    return 0;   
} 
