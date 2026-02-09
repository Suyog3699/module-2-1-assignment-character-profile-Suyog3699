# Module 2.1: CharacterProfile - Rule of Three

## Overview

In this assignment, you'll implement the **Rule of Three** for a `CharacterProfile` class that manages heap-allocated memory. This is a fundamental C++ concept that ensures proper resource management when your class owns dynamically allocated resources.

## Learning Objectives

By completing this assignment, you will:

- Understand why classes that manage heap memory need special member functions
- Implement a **destructor** to prevent memory leaks
- Implement a **copy constructor** that performs deep copying
- Implement a **move constructor** that efficiently transfers ownership
- Use `std::move()` and `std::exchange()` for move semantics
- Understand the `noexcept` specifier and why it matters for `std::vector`

## The Rule of Three (Plus Move)

When a class manages a resource (like heap memory), the compiler-generated defaults will perform **shallow copies**, leading to:

1. **Double-free bugs**: Two objects try to delete the same memory
2. **Memory leaks**: Copied objects don't properly clean up
3. **Dangling pointers**: One object deletes memory another still uses

The **Rule of Three** states: If you need a custom destructor, copy constructor, OR copy assignment operator, you probably need all three.

In modern C++ (C++11+), we extend this to the **Rule of Five** by adding move constructor and move assignment operator. For this assignment, we focus on the destructor and both constructors (assignment operators are deleted).

## Project Structure

```
module2.1-character-profile/
├── include/
│   ├── Stats.h              # Simple struct for character statistics
│   ├── CharacterProfile.h   # Class declaration (provided)
│   └── AddrUtil.h           # Utility for displaying memory addresses
├── src/
│   ├── Stats.cpp            # Stats implementation (provided)
│   ├── CharacterProfile.cpp # YOUR IMPLEMENTATION (TODOs)
│   └── main.cpp             # YOUR IMPLEMENTATION (TODOs)
├── tests/
│   └── character_profile_test.cpp  # Google Test cases
└── CMakeLists.txt           # Build configuration
```

## Your Tasks

### Part 1: Implement the Rule of Three (CharacterProfile.cpp)

Complete the three TODO sections in `src/CharacterProfile.cpp`:

#### TODO 1: Destructor (`~CharacterProfile`)
- Print a message showing what's being destroyed
- Delete the heap-allocated `stats_` pointer
- Handle the case where `stats_` might be `nullptr` (after a move)

#### TODO 2: Copy Constructor
- Initialize all members from the `other` object
- **CRITICAL**: Perform a **deep copy** of `stats_` using `new Stats(*other.stats_)`
- Print a message showing the copy operation

#### TODO 3: Move Constructor
- Transfer ownership of resources from `other`
- Use `std::move()` for the string member
- Use `std::exchange()` to steal the pointer and leave `other.stats_` as `nullptr`
- Mark the function as `noexcept`
- Print a message showing the move operation

### Part 2: Demonstrate in main.cpp

Complete the TODO sections in `src/main.cpp` to demonstrate:

1. Creating a `CharacterProfile` with `Stats`
2. Using the copy constructor and verifying deep copy
3. Modifying a copy to prove independence from the original
4. Using the move constructor with `std::move()`
5. Observing destructor behavior

## Key Concepts

### Deep Copy vs Shallow Copy

```cpp
// SHALLOW COPY (BAD for raw pointers!)
stats_ = other.stats_;  // Both point to SAME memory!

// DEEP COPY (CORRECT)
stats_ = new Stats(*other.stats_);  // Allocate NEW memory, copy data
```

### Move Semantics

```cpp
// std::move() - casts to rvalue reference, enabling move
CharacterProfile moved(std::move(original));

// std::exchange() - returns old value, sets new value atomically
stats_ = std::exchange(other.stats_, nullptr);  // Steal pointer, leave nullptr
```

### Why `noexcept` Matters

```cpp
CharacterProfile(CharacterProfile&& other) noexcept;  // Promise: won't throw
```

`std::vector` will only use move constructors if they're marked `noexcept`. Otherwise, it falls back to copying for safety during reallocation.

## Expected Output

When your implementation is complete, running the program should produce output similar to this (memory addresses will vary):

```
=== CharacterProfile: Rule of Three Demo ===

--- Part 1: Create Original ---
Constructor (STACK 1A2B3): name="Hero", level=5, stats={STR=10, DEX=15, INT=12, LCK=8} (HEAP 4C5D6)
       original  STACK 1A2B3  name="Hero"       level=5     stats={STR=10, DEX=15, INT=12, LCK=8} HEAP 4C5D6  (just created)

--- Part 2: Copy Constructor (Deep Copy) ---
Copy Constructor (STACK 7E8F9): name="Hero", copied stats from HEAP 4C5D6 to HEAP A1B2C
       original  STACK 1A2B3  name="Hero"       level=5     stats={STR=10, DEX=15, INT=12, LCK=8} HEAP 4C5D6  (unchanged)
         copied  STACK 7E8F9  name="Hero"       level=5     stats={STR=10, DEX=15, INT=12, LCK=8} HEAP A1B2C  (new heap address!)
       original  STACK 1A2B3  name="Hero"       level=5     stats={STR=10, DEX=15, INT=12, LCK=8} HEAP 4C5D6  (still Hero)
         copied  STACK 7E8F9  name="Sidekick"   level=3     stats={STR=10, DEX=15, INT=12, LCK=8} HEAP A1B2C  (now Sidekick)

--- Part 3: Move Constructor (Ownership Transfer) ---
Constructor (STACK D3E4F): name="Mage", level=10, stats={STR=8, DEX=10, INT=18, LCK=5} (HEAP F5A6B)
    tempProfile  STACK D3E4F  name="Mage"       level=10    stats={STR=8, DEX=10, INT=18, LCK=5} HEAP F5A6B  (before move)
Move Constructor (STACK C7D8E): name="Mage", took ownership of stats at HEAP F5A6B
    tempProfile  STACK D3E4F  name=""           level=10    stats=(moved)  (after move - stats is nullptr!)
          moved  STACK C7D8E  name="Mage"       level=10    stats={STR=8, DEX=10, INT=18, LCK=5} HEAP F5A6B  (SAME heap address as tempProfile had!)

--- Part 4: Observe Destructors ---
Watch the destructor messages as main() returns.
The moved-from object (tempProfile) will show '(moved)' because stats_ is nullptr.

Destructor (STACK C7D8E): name="Mage", stats={STR=8, DEX=10, INT=18, LCK=5} (HEAP F5A6B)
Destructor (STACK D3E4F): name="", stats=(moved)
Destructor (STACK 7E8F9): name="Sidekick", stats={STR=10, DEX=15, INT=12, LCK=8} (HEAP A1B2C)
Destructor (STACK 1A2B3): name="Hero", stats={STR=10, DEX=15, INT=12, LCK=8} (HEAP 4C5D6)
```

**Key observations:**
- **Copy Constructor**: Notice `copied` gets a NEW heap address (`A1B2C`) different from `original` (`4C5D6`) - this is the deep copy!
- **Move Constructor**: Notice `moved` has the SAME heap address (`F5A6B`) that `tempProfile` had - the pointer was transferred, not copied
- **After Move**: `tempProfile` shows `(moved)` because its `stats_` pointer is now `nullptr`
- **Destructors**: Called in reverse order of construction (stack unwinding)

## Grading (80 points)

| Component | Points | Description |
|-----------|--------|-------------|
| Destructor | 20 | Properly deletes heap memory, handles nullptr |
| Copy Constructor | 20 | Deep copies all members, allocates new heap memory |
| Move Constructor | 20 | Transfers ownership, uses std::exchange, is noexcept |
| main.cpp TODOs | 20 | Demonstrates copy and move behavior correctly |

## Common Mistakes to Avoid

1. **Shallow copy in copy constructor**: `stats_ = other.stats_` creates shared ownership
2. **Forgetting to delete in destructor**: Memory leak!
3. **Not setting moved-from pointer to nullptr**: Double-free when source destructs
4. **Missing `noexcept` on move constructor**: Vector won't use your move
5. **Forgetting initializer list syntax**: Use `: name_(x), level_(y)` not assignments in body

## Tips for Success

1. **Read the comments** in CharacterProfile.cpp - they contain the exact patterns to use
2. **Watch the addresses** in the output to verify deep copy vs move
3. **Run tests frequently** as you implement each function
4. **Use the debugger** if you get crashes - likely a nullptr or double-free

## Resources

- [C++ Rule of Three/Five/Zero](https://en.cppreference.com/w/cpp/language/rule_of_three)
- [std::move](https://en.cppreference.com/w/cpp/utility/move)
- [std::exchange](https://en.cppreference.com/w/cpp/utility/exchange)
- [noexcept specifier](https://en.cppreference.com/w/cpp/language/noexcept_spec)
