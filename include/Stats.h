#pragma once

#include <iostream>

// Stats is a simple struct that holds character statistics.
// This is similar to Bio in Code-Together 4.
//
// We use a STRUCT (not a class) because:
//   - All members are public (no encapsulation needed)
//   - There are no invariants to protect (any combination of values is valid)
//   - It's just a plain data holder
//
// Compare this to CharacterProfile which uses a CLASS because it has
// invariants (name must not be empty, level must be positive) and
// owns heap memory that needs careful management.
struct Stats {
    int strength;     // physical power
    int dexterity;    // agility and reflexes
    int intelligence; // mental acuity
    int luck;         // fortune and chance

    // Prints stats in a comma-separated format
    // Example output: "STR=10, DEX=15, INT=12, LCK=8"
    void print() const;
};
