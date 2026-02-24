#include "CharacterProfile.h"
#include <iostream>
#include <utility>

int main() {
    std::cout << "=== CharacterProfile: Rule of Three Demo ===\n\n";

    // Part 1: Original
    std::cout << "--- Part 1: Create Original ---\n";
    Stats heroStats{10, 15, 12, 8};
    CharacterProfile original("Hero", 5, heroStats);
    original.print("original", "just created");

    // Part 2: Copy Constructor
    std::cout << "\n--- Part 2: Copy Constructor (Deep Copy) ---\n";
    CharacterProfile copied(original);
    original.print("original", "unchanged");
    copied.print("copied", "new heap address!");
    copied.setName("Sidekick");
    copied.setLevel(3);
    original.print("original", "still Hero");
    copied.print("copied", "now Sidekick");

    // Part 3: Move Constructor
    std::cout << "\n--- Part 3: Move Constructor (Ownership Transfer) ---\n";
    Stats mageStats{8, 10, 18, 5};
    CharacterProfile tempProfile("Mage", 10, mageStats);
    tempProfile.print("tempProfile", "before move");
    CharacterProfile moved(std::move(tempProfile));
    tempProfile.print("tempProfile", "after move - stats is nullptr!");
    moved.print("moved", "SAME heap address as tempProfile had!");

    // Part 4: Observe Destructors
    std::cout << "\n--- Part 4: Observe Destructors ---\n";
    std::cout << "Watch the destructor messages as main() returns.\n";
    std::cout << "The moved-from object (tempProfile) will show '(moved)' because stats_ is nullptr.\n\n";

    return 0;
}