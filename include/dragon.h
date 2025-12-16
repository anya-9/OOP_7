#pragma once
#include "npc.h"

struct Dragon : public NPC {
    Dragon(const std::string& name, int x, int y);
    Dragon(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> visitor) override;

    bool visit(std::shared_ptr<Dragon> other) override;
    bool visit(std::shared_ptr<Knight> other) override;
    bool visit(std::shared_ptr<Toad> other) override;
    NpcType get_type() const override { return DragonType;} 
};