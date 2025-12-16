#pragma once 
#include <memory>
#include <ostream>
#include <iostream>
#include <mutex>
#include <atomic>
#include <string>
#include <vector>

struct Dragon;
struct Knight;
struct Toad;

enum NpcType {
    Unknown = 0,
    DragonType = 1,
    KnightType = 2,  
    ToadType = 3   
};

struct IFightObserver {
    virtual void on_fight(const std::shared_ptr<class NPC> attacker, const std::shared_ptr<class NPC> defender, bool win) = 0;
    virtual ~IFightObserver() = default;
};

struct Visitor {
    virtual bool visit(std::shared_ptr<Dragon> other) = 0;
    virtual bool visit(std::shared_ptr<Knight> other) = 0;
    virtual bool visit(std::shared_ptr<Toad> other) = 0;
    virtual ~Visitor() = default;
};

struct NPC : public std::enable_shared_from_this<NPC>, public Visitor {
private: 
    mutable std::mutex mtx;

protected: 
    std::atomic<bool> alive{true};

public:
    NpcType type;  
    std::string name; 
    int x{0};
    int y{0};
    std::vector<std::shared_ptr<IFightObserver>> observers;  

    NPC(NpcType t, const std::string& _name, int _x, int _y);
    NPC(NpcType t, std::istream &is);
    void subscribe(std::shared_ptr<IFightObserver> observer);  
    void fight_notify(const std::shared_ptr<NPC> defender, bool win); 
    bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;
 
    void move(int shift_x, int shift_y, int max_x, int max_y);
    bool is_alive() const;
    void must_die();
    virtual NpcType get_type() const;
    std::pair<int, int> position() const; 

    virtual bool accept(std::shared_ptr<NPC> visitor) = 0;
    virtual void print() = 0;
    virtual void save(std::ostream &os);
    friend std::ostream &operator<<(std::ostream &os, const NPC &npc);
};  
