#include <gtest/gtest.h>
#include "factory.h"
#include "dragon.h"
#include "toad.h"
#include "knight.h"
#include "npc.h"
#include <filesystem>
#include <thread>
#include <chrono>
#include <atomic>

class DungeonMultiThreadTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::filesystem::remove("npc.txt");
        std::filesystem::remove("log.txt");
    }

    void TearDown() override {
        std::filesystem::remove("npc.txt");
        std::filesystem::remove("log.txt");
    }
};

TEST_F(DungeonMultiThreadTest, FactoryCreatesCorrectTypes) {
    auto dragon = factory(DragonType, "1", 10, 20);
    auto knight = factory(KnightType, "2", 30, 40);
    auto toad = factory(ToadType, "3", 50, 60);

    ASSERT_NE(dragon, nullptr);
    ASSERT_NE(knight, nullptr);
    ASSERT_NE(toad, nullptr);

    EXPECT_EQ(dragon->get_type(), DragonType);
    EXPECT_EQ(knight->get_type(), KnightType);
    EXPECT_EQ(toad->get_type(), ToadType);

    EXPECT_EQ(dragon->name, "1");
    EXPECT_EQ(knight->name, "2");
    EXPECT_EQ(toad->name, "3");

    auto [x, y] = dragon->position();
    EXPECT_EQ(x, 10);
    EXPECT_EQ(y, 20);
}

TEST_F(DungeonMultiThreadTest, SaveAndLoadPreservesData) {
    set_t original;
    original.insert(factory(DragonType, "10", 100, 150));
    original.insert(factory(KnightType, "20", 200, 250));
    original.insert(factory(ToadType, "30", 300, 350));

    save(original, "npc.txt");
    set_t loaded = load("npc.txt");

    EXPECT_EQ(loaded.size(), 3);

    auto it = loaded.begin();
    EXPECT_EQ((*it)->get_type(), DragonType);
    EXPECT_EQ((*it)->name, "10");
    
    auto [x1, y1] = (*it)->position();
    EXPECT_EQ(x1, 100);
    EXPECT_EQ(y1, 150);
    ++it;

    EXPECT_EQ((*it)->get_type(), KnightType);
    EXPECT_EQ((*it)->name, "20");
    
    auto [x2, y2] = (*it)->position();
    EXPECT_EQ(x2, 200);
    EXPECT_EQ(y2, 250);
    ++it;

    EXPECT_EQ((*it)->get_type(), ToadType);
    EXPECT_EQ((*it)->name, "30");
    
    auto [x3, y3] = (*it)->position();
    EXPECT_EQ(x3, 300);
    EXPECT_EQ(y3, 350);
}

TEST_F(DungeonMultiThreadTest, IsCloseWorksCorrectly) {
    auto npc1 = factory(DragonType, "A", 10, 10);
    auto npc2 = factory(KnightType, "B", 15, 15);

    EXPECT_TRUE(npc1->is_close(npc2, 10));
    EXPECT_FALSE(npc1->is_close(npc2, 5));
}

TEST_F(DungeonMultiThreadTest, MoveMethodWorks) {
    auto npc = factory(DragonType, "D", 50, 50);
    
    auto [start_x, start_y] = npc->position();
    EXPECT_EQ(start_x, 50);
    EXPECT_EQ(start_y, 50);
    
    npc->move(10, 20, 100, 100);
    
    auto [new_x, new_y] = npc->position();
    EXPECT_EQ(new_x, 60);
    EXPECT_EQ(new_y, 70);
    
    npc->move(100, 100, 100, 100);
    auto [bound_x, bound_y] = npc->position();
    EXPECT_EQ(bound_x, 99);
    EXPECT_EQ(bound_y, 99);
    
    npc->move(-200, -200, 100, 100);
    auto [min_x, min_y] = npc->position();
    EXPECT_EQ(min_x, 0);
    EXPECT_EQ(min_y, 0);
}

TEST_F(DungeonMultiThreadTest, IsAliveAndMustDieWork) {
    auto npc = factory(KnightType, "K", 10, 10);
    EXPECT_TRUE(npc->is_alive());
    npc->must_die();
    EXPECT_FALSE(npc->is_alive());    
    
    auto [x_before, y_before] = npc->position();
    npc->move(10, 10, 100, 100);
    auto [x_after, y_after] = npc->position();
    
    EXPECT_EQ(x_before, x_after);   
    EXPECT_EQ(y_before, y_after);
}

TEST_F(DungeonMultiThreadTest, DragonKillsKnight) {
    auto dragon = factory(DragonType, "D", 10, 10);
    auto knight = factory(KnightType, "K", 10, 10);

    bool result = knight->accept(dragon);
    EXPECT_TRUE(result);
}

TEST_F(DungeonMultiThreadTest, KnightKillsDragon) {
    auto dragon = factory(DragonType, "D", 20, 20);
    auto knight = factory(KnightType, "K", 20, 20);

    bool result = dragon->accept(knight);
    EXPECT_TRUE(result);
}

TEST_F(DungeonMultiThreadTest, ToadKillsEveryone) {
    auto toad = factory(ToadType, "T1", 30, 30);
    auto dragon = factory(DragonType, "D", 30, 30);
    auto knight = factory(KnightType, "K", 30, 30);
    auto toad2 = factory(ToadType, "T2", 30, 30);

    EXPECT_TRUE(dragon->accept(toad));
    EXPECT_TRUE(knight->accept(toad));
    EXPECT_TRUE(toad2->accept(toad));
}

TEST_F(DungeonMultiThreadTest, FightFunctionKillsCorrectNPCs) {
    set_t npcs;
    npcs.insert(factory(DragonType, "D", 1, 1));
    npcs.insert(factory(KnightType, "K", 1, 1));
    npcs.insert(factory(ToadType, "T", 400, 400));

    auto dead = fight(npcs, 5);

    EXPECT_EQ(dead.size(), 2);
    EXPECT_EQ(npcs.size(), 3);

    for (const auto& d : dead) {
        npcs.erase(d);
    }
    EXPECT_EQ(npcs.size(), 1);
    EXPECT_EQ((*npcs.begin())->get_type(), ToadType);
    EXPECT_EQ((*npcs.begin())->name, "T");
}

TEST_F(DungeonMultiThreadTest, ThreadSafePositionAccess) {
    auto npc = factory(DragonType, "ThreadTest", 10, 10);
    
    std::atomic<int> read_count{0};
    const int num_threads = 10;
    const int reads_per_thread = 1000;
    
    auto reader = [&]() {
        for (int i = 0; i < reads_per_thread; ++i) {
            auto [x, y] = npc->position();
            EXPECT_GE(x, 0);          
            EXPECT_GE(y, 0);
            EXPECT_LE(x, 10);
            EXPECT_LE(y, 10);
            ++read_count;
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(reader);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    EXPECT_EQ(read_count, num_threads * reads_per_thread);
}

TEST_F(DungeonMultiThreadTest, ConcurrentMoveOperations) {
    auto npc = factory(KnightType, "ConcurrentMove", 50, 50);
    
    const int num_threads = 5;
    const int moves_per_thread = 100;
    
    auto mover = [&]() {
        for (int i = 0; i < moves_per_thread; ++i) {
            npc->move(1, 1, 100, 100);
            std::this_thread::sleep_for(std::chrono::microseconds(10));
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(mover);
    }
    
    for (auto& t : threads) {
        t.join();
    }

    auto [x, y] = npc->position();
    EXPECT_GE(x, 0);
    EXPECT_GE(y, 0);
    EXPECT_LE(x, 100);
    EXPECT_LE(y, 100);
}

TEST_F(DungeonMultiThreadTest, ObserverNotifications) {
    auto attacker = factory(DragonType, "Attacker", 0, 0);
    auto defender = factory(KnightType, "Defender", 0, 0);
    
    struct TestObserver : public IFightObserver {
        std::atomic<int> notification_count{0};
        std::shared_ptr<NPC> last_attacker;
        std::shared_ptr<NPC> last_defender;
        bool last_win{false};
        
        void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) override {
            ++notification_count;
            last_attacker = attacker;
            last_defender = defender;
            last_win = win;
        }
    };
    
    auto test_observer = std::make_shared<TestObserver>();
    attacker->subscribe(test_observer);
    
    bool result = defender->accept(attacker);
    EXPECT_TRUE(result);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    EXPECT_GT(test_observer->notification_count, 0);
    EXPECT_TRUE(test_observer->last_win);
}

TEST_F(DungeonMultiThreadTest, SetOperationsThreadSafe) {
    set_t npc_set;
    const int num_npcs = 100;
    const int num_threads = 5;
    
        auto creator = [&](int start_id) {
        for (int i = 0; i < num_npcs / num_threads; ++i) {
            auto npc = factory(DragonType, 
                              "NPC_" + std::to_string(start_id + i), 
                              i * 10, 
                              i * 10);
            {
                npc_set.insert(npc);
            }
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(creator, i * (num_npcs / num_threads));
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    EXPECT_EQ(npc_set.size(), num_npcs);
}

TEST_F(DungeonMultiThreadTest, DistanceCalculationsCorrect) {
    auto npc1 = factory(DragonType, "N1", 0, 0);
    auto npc2 = factory(KnightType, "N2", 3, 4);
    
    EXPECT_TRUE(npc1->is_close(npc2, 5)); 
    EXPECT_TRUE(npc1->is_close(npc2, 6));  
    EXPECT_FALSE(npc1->is_close(npc2, 4)); 
    
    auto npc3 = factory(ToadType, "N3", 100, 100);
    EXPECT_FALSE(npc1->is_close(npc3, 50));
}

TEST_F(DungeonMultiThreadTest, MultipleObservers) {
    auto npc = factory(DragonType, "MultiObs", 10, 10);
    
    struct CounterObserver : public IFightObserver {
        std::atomic<int> count{0};
        void on_fight(const std::shared_ptr<NPC> attacker, 
                     const std::shared_ptr<NPC> defender, 
                     bool win) override {
            ++count;
        }
    };
    
    auto obs1 = std::make_shared<CounterObserver>();
    auto obs2 = std::make_shared<CounterObserver>();
    auto obs3 = std::make_shared<CounterObserver>();
    
    npc->subscribe(obs1);
    npc->subscribe(obs2);
    npc->subscribe(obs3);
    
    auto other = factory(KnightType, "Other", 10, 10);
    bool result = other->accept(npc);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    EXPECT_GT(obs1->count, 0);
    EXPECT_GT(obs2->count, 0);
    EXPECT_GT(obs3->count, 0);
}

