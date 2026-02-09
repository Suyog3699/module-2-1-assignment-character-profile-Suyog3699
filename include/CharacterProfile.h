#pragma once

#include "Stats.h"
#include <iostream>
#include <stdexcept>
#include <string>

// CharacterProfile represents a game character with a name, level, and stats.
// The stats are stored on the HEAP (via a raw pointer), which means we must
// implement the Rule of Three:
//   1. Destructor - to free the heap memory
//   2. Copy Constructor - to perform a deep copy (not shallow!)
//   3. Move Constructor - to efficiently transfer ownership
//
// This is a CLASS (not a struct) because we have invariants to protect:
//   - name_ must not be empty
//   - level_ must be positive
//
// Compare this to Stats, which is a STRUCT because it has no invariants -
// any combination of stat values is valid (even negative values for debuffs).
class CharacterProfile {
public:
    // Constructor: creates a new Stats on the heap from the given stats
    // Validates that name is not empty and level is positive
    CharacterProfile(const std::string& name, int level, const Stats& stats);

    // Destructor: frees the heap-allocated Stats
    ~CharacterProfile();

    // Copy constructor: performs a DEEP COPY of the Stats
    // (allocates new heap memory, copies the data)
    CharacterProfile(const CharacterProfile& other);

    // Move constructor: TRANSFERS ownership of the Stats pointer
    // (no new allocation, just takes the other's pointer)
    // noexcept: required for std::vector to use move during reallocation
    CharacterProfile(CharacterProfile&& other) noexcept;

    // Delete assignment operators to keep this example focused on constructors
    CharacterProfile& operator=(const CharacterProfile& other) = delete;
    CharacterProfile& operator=(CharacterProfile&& other) = delete;

    // Prints profile info with a label and optional state hint
    // Shows both stack address (this) and heap address (stats_)
    void print(const std::string& label, const std::string& state = "") const;

    // Getters
    const std::string& getName() const;
    int getLevel() const;
    const Stats& getStats() const;

    // Setters with validation
    void setName(const std::string& name);
    void setLevel(int level);

private:
    std::string name_;  // character name (stack-allocated)
    int level_;         // character level (stack-allocated)
    Stats* stats_;      // pointer to Stats on the heap (requires manual management)
};
