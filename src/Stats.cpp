#include "Stats.h"

// Prints stats in a comma-separated format
// Example output: "STR=10, DEX=15, INT=12, LCK=8"
void Stats::print() const {
    std::cout << "STR=" << strength
              << ", DEX=" << dexterity
              << ", INT=" << intelligence
              << ", LCK=" << luck;
}
