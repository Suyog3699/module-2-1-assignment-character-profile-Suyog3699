#include <gtest/gtest.h>
#include <sstream>
#include <iostream>
#include "CharacterProfile.h"
#include "Stats.h"

// ==================== Stats Struct Tests ====================

TEST(StatsTest, MembersAreAccessible) {
    Stats s{10, 15, 12, 8};
    EXPECT_EQ(s.strength, 10);
    EXPECT_EQ(s.dexterity, 15);
    EXPECT_EQ(s.intelligence, 12);
    EXPECT_EQ(s.luck, 8);
}

TEST(StatsTest, PrintOutputsInfo) {
    Stats s{10, 15, 12, 8};

    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());
    s.print();
    std::cout.rdbuf(oldCout);

    std::string output = buffer.str();
    EXPECT_TRUE(output.find("STR=10") != std::string::npos);
    EXPECT_TRUE(output.find("DEX=15") != std::string::npos);
}

// ==================== Constructor Tests ====================

TEST(CharacterProfileTest, ConstructorSetsName) {
    Stats s{10, 10, 10, 10};
    CharacterProfile cp("Hero", 5, s);
    EXPECT_EQ(cp.getName(), "Hero");
}

TEST(CharacterProfileTest, ConstructorSetsLevel) {
    Stats s{10, 10, 10, 10};
    CharacterProfile cp("Hero", 5, s);
    EXPECT_EQ(cp.getLevel(), 5);
}

TEST(CharacterProfileTest, ConstructorSetsStats) {
    Stats s{10, 15, 12, 8};
    CharacterProfile cp("Hero", 5, s);
    const Stats& stats = cp.getStats();
    EXPECT_EQ(stats.strength, 10);
    EXPECT_EQ(stats.dexterity, 15);
}

TEST(CharacterProfileTest, ConstructorRejectsEmptyName) {
    Stats s{10, 10, 10, 10};
    EXPECT_THROW(CharacterProfile("", 5, s), std::invalid_argument);
}

TEST(CharacterProfileTest, ConstructorRejectsZeroLevel) {
    Stats s{10, 10, 10, 10};
    EXPECT_THROW(CharacterProfile("Hero", 0, s), std::invalid_argument);
}

// ==================== Destructor Tests ====================

TEST(CharacterProfileTest, DestructorDoesNotCrash) {
    Stats s{10, 10, 10, 10};
    CharacterProfile* cp = new CharacterProfile("Hero", 5, s);
    EXPECT_NO_THROW(delete cp);
}

// ==================== Copy Constructor Tests ====================

TEST(CharacterProfileTest, CopyConstructorCopiesName) {
    Stats s{10, 10, 10, 10};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile copied(original);
    EXPECT_EQ(copied.getName(), "Hero");
}

TEST(CharacterProfileTest, CopyConstructorCopiesLevel) {
    Stats s{10, 10, 10, 10};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile copied(original);
    EXPECT_EQ(copied.getLevel(), 5);
}

TEST(CharacterProfileTest, CopyConstructorDeepCopiesStats) {
    Stats s{10, 15, 12, 8};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile copied(original);

    // Stats should have same VALUES
    EXPECT_EQ(copied.getStats().strength, 10);
    EXPECT_EQ(copied.getStats().dexterity, 15);

    // But DIFFERENT memory addresses (deep copy, not shallow)
    EXPECT_NE(&original.getStats(), &copied.getStats());
}

TEST(CharacterProfileTest, CopyConstructorIsIndependent) {
    Stats s{10, 10, 10, 10};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile copied(original);

    // Modify the copy
    copied.setName("Sidekick");
    copied.setLevel(3);

    // Original should be unchanged
    EXPECT_EQ(original.getName(), "Hero");
    EXPECT_EQ(original.getLevel(), 5);
}

// ==================== Move Constructor Tests ====================

TEST(CharacterProfileTest, MoveConstructorTransfersName) {
    Stats s{10, 10, 10, 10};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile moved(std::move(original));
    EXPECT_EQ(moved.getName(), "Hero");
}

TEST(CharacterProfileTest, MoveConstructorTransfersLevel) {
    Stats s{10, 10, 10, 10};
    CharacterProfile original("Hero", 5, s);
    CharacterProfile moved(std::move(original));
    EXPECT_EQ(moved.getLevel(), 5);
}

TEST(CharacterProfileTest, MoveConstructorTransfersStats) {
    Stats s{10, 15, 12, 8};
    CharacterProfile original("Hero", 5, s);

    // Get the heap address before move
    const Stats* originalStatsAddr = &original.getStats();

    CharacterProfile moved(std::move(original));

    // Moved object should have SAME heap address (pointer was stolen)
    EXPECT_EQ(&moved.getStats(), originalStatsAddr);
}

// ==================== Setter Validation Tests ====================

TEST(CharacterProfileTest, SetNameRejectsEmpty) {
    Stats s{10, 10, 10, 10};
    CharacterProfile cp("Hero", 5, s);
    EXPECT_THROW(cp.setName(""), std::invalid_argument);
}

TEST(CharacterProfileTest, SetLevelRejectsZero) {
    Stats s{10, 10, 10, 10};
    CharacterProfile cp("Hero", 5, s);
    EXPECT_THROW(cp.setLevel(0), std::invalid_argument);
}
