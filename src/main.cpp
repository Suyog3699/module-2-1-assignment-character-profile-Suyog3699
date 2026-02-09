#include "CharacterProfile.h"
#include <iostream>

int main() {
    std::cout << "=== CharacterProfile: Rule of Three Demo ===\n\n";

    // ==================== Part 1: Create Original ====================

    std::cout << "--- Part 1: Create Original ---\n";

    // TODO 1: Create a Stats struct with values: strength=10, dexterity=15, intelligence=12, luck=8
    //         Then create a CharacterProfile named "Hero" at level 5 with those stats.
    //         Store it in a variable called "original".
    //
    // HINT: Stats is a struct, so you can use aggregate initialization:
    //       Stats myStats{10, 15, 12, 8};
    //       CharacterProfile original("Hero", 5, myStats);


    // TODO 2: Print the original profile using original.print("original", "just created")


    // ==================== Part 2: Copy Constructor ====================

    std::cout << "\n--- Part 2: Copy Constructor (Deep Copy) ---\n";

    // TODO 3: Create a copy of the original using the COPY CONSTRUCTOR.
    //         Store it in a variable called "copied".
    //
    // HINT: CharacterProfile copied(original);
    //       This calls the copy constructor, which should allocate NEW heap memory.


    // TODO 4: Print both profiles. Notice they have DIFFERENT heap addresses.
    //         - original.print("original", "unchanged")
    //         - copied.print("copied", "new heap address!")


    // TODO 5: Modify the copy's name to "Sidekick" and level to 3.
    //         Then print both profiles to prove they are INDEPENDENT.
    //
    // HINT: copied.setName("Sidekick");
    //       copied.setLevel(3);
    //       original.print("original", "still Hero")
    //       copied.print("copied", "now Sidekick")


    // ==================== Part 3: Move Constructor ====================

    std::cout << "\n--- Part 3: Move Constructor (Ownership Transfer) ---\n";

    // TODO 6: Create a NEW CharacterProfile called "tempProfile" with:
    //         name="Mage", level=10, stats={8, 10, 18, 5}
    //
    // HINT: Stats mageStats{8, 10, 18, 5};
    //       CharacterProfile tempProfile("Mage", 10, mageStats);


    // TODO 7: Print tempProfile to see its heap address.
    //         - tempProfile.print("tempProfile", "before move")


    // TODO 8: Move tempProfile into a new variable called "moved" using std::move.
    //         Then print both to see the ownership transfer.
    //
    // HINT: CharacterProfile moved(std::move(tempProfile));
    //       tempProfile.print("tempProfile", "after move - stats is nullptr!")
    //       moved.print("moved", "SAME heap address as tempProfile had!")


    // ==================== Part 4: Observe Destructors ====================

    std::cout << "\n--- Part 4: Observe Destructors ---\n";
    std::cout << "Watch the destructor messages as main() returns.\n";
    std::cout << "The moved-from object (tempProfile) will show '(moved)' because stats_ is nullptr.\n\n";

    return 0;
}
