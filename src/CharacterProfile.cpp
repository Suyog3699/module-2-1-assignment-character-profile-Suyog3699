#include "CharacterProfile.h"
#include "AddrUtil.h"
#include <iomanip>
#include <utility>

// Constructor: copies name and level, allocates a new Stats on the heap
CharacterProfile::CharacterProfile(const std::string& name, int level, const Stats& stats)
    : name_(name),
      level_(level),
      stats_(new Stats(stats)) {

    // Validate invariants
    if (name_.empty()) {
        throw std::invalid_argument("CharacterProfile name must not be empty");
    }
    if (level_ <= 0) {
        throw std::invalid_argument("CharacterProfile level must be positive");
    }

    // Log construction
    std::cout << "Constructor (STACK " << shortAddr(this) << "): "
              << "name=\"" << name_ << "\", level=" << level_
              << ", stats={"; stats_->print(); std::cout << "} (HEAP " << shortAddr(stats_) << ")\n";
}

// =============================================================================
// TODO 1: Destructor
// =============================================================================
// The destructor is called automatically when the object goes out of scope.
// Since we allocated stats_ on the heap with 'new', we must free it with 'delete'.
//
// Steps:
//   1. Print a message showing what's being destroyed (use the logging pattern below)
//   2. Check if stats_ is not nullptr before printing its contents
//   3. Delete stats_ (delete on nullptr is safe and does nothing)
//
// Logging pattern (copy this structure):
//   std::cout << "Destructor (STACK " << shortAddr(this) << "): "
//             << "name=\"" << name_ << "\", stats=";
//   if (stats_) {
//       std::cout << "{"; stats_->print(); std::cout << "} (HEAP " << shortAddr(stats_) << ")";
//   } else {
//       std::cout << "(moved)";
//   }
//   std::cout << "\n";
// =============================================================================
CharacterProfile::~CharacterProfile() {
    std::cout << "Destructor (STACK " << shortAddr(this) << "): "
              << "name=\"" << name_ << "\", stats=";
    if (stats_) {
        std::cout << "{"; stats_->print(); std::cout << "} (HEAP " << shortAddr(stats_) << ")";
    } else {
        std::cout << "(moved)";
    }
    std::cout << "\n";
    delete stats_;
}

// =============================================================================
// TODO 2: Copy Constructor
// =============================================================================
// The copy constructor creates a NEW object as a copy of an existing one.
// Since we own a raw pointer (stats_), we must perform a DEEP COPY:
//   - Allocate NEW heap memory for our own Stats
//   - Copy the data from other's Stats into our new Stats
//
// If we just copied the pointer (shallow copy), both objects would point to
// the SAME heap memory. When one is destroyed, the other has a dangling pointer!
//
// Syntax reminder:
//   - "other.stats_" is a pointer (Stats*)
//   - "*other.stats_" dereferences it to get the actual Stats object
//   - "new Stats(*other.stats_)" allocates a new Stats and copies the data into it
//
// Steps:
//   1. Initialize name_ from other.name_ (string copy)
//   2. Initialize level_ from other.level_ (int copy)
//   3. Initialize stats_ with: new Stats(*other.stats_)  <-- DEEP COPY
//   4. Print a message showing the copy (use the logging pattern below)
//
// Logging pattern (put this in the constructor body):
//   std::cout << "Copy Constructor (STACK " << shortAddr(this) << "): "
//             << "name=\"" << name_ << "\", copied stats from HEAP " << shortAddr(other.stats_)
//             << " to HEAP " << shortAddr(stats_) << "\n";
// =============================================================================
CharacterProfile::CharacterProfile(const CharacterProfile& other)
    : name_(other.name_),
      level_(other.level_),
      stats_(new Stats(*other.stats_))
{
    std::cout << "Copy Constructor (STACK " << shortAddr(this) << "): "
              << "name=\"" << name_ << "\", copied stats from HEAP " << shortAddr(other.stats_)
              << " to HEAP " << shortAddr(stats_) << "\n";
}

// =============================================================================
// TODO 3: Move Constructor
// =============================================================================
// The move constructor TRANSFERS ownership of resources from a temporary object.
// Instead of allocating new memory and copying, we "steal" the other's pointer.
// This is much faster because no heap allocation is needed!
//
// After the move, "other" is left in a "valid but unspecified" state.
// We set other.stats_ to nullptr so its destructor won't delete our Stats.
//
// Key tools:
//   - std::move(other.name_): transfers the string's internal buffer
//   - std::exchange(other.stats_, nullptr): returns other.stats_ and sets it to nullptr
//
// The "noexcept" keyword is a promise that this function will never throw.
// This is important because std::vector will REFUSE to use move unless it's noexcept.
// (If a move threw mid-reallocation, the vector would be in an unrecoverable state.)
//
// Steps:
//   1. Initialize name_ with: std::move(other.name_)  <-- transfers the string
//   2. Initialize level_ from other.level_ (int copy - primitives have nothing to "steal")
//   3. Initialize stats_ with: std::exchange(other.stats_, nullptr)  <-- steals the pointer
//   4. Print a message showing the move (use the logging pattern below)
//
// Logging pattern (put this in the constructor body):
//   std::cout << "Move Constructor (STACK " << shortAddr(this) << "): "
//             << "name=\"" << name_ << "\", took ownership of stats at HEAP "
//             << shortAddr(stats_) << "\n";
// =============================================================================
CharacterProfile::CharacterProfile(CharacterProfile&& other) noexcept
    : name_(std::move(other.name_)),
      level_(other.level_),
      stats_(std::exchange(other.stats_, nullptr))
{
    std::cout << "Move Constructor (STACK " << shortAddr(this) << "): "
              << "name=\"" << name_ << "\", took ownership of stats at HEAP "
              << shortAddr(stats_) << "\n";
}

// Prints profile info with a label and optional state hint
void CharacterProfile::print(const std::string& label, const std::string& state) const {
    std::cout << std::right << std::setw(15) << label
              << "  STACK " << shortAddr(this)
              << "  name=" << std::left << std::setw(12) << ("\"" + name_ + "\"")
              << "  level=" << std::setw(4) << level_
              << "  stats=";

    if (stats_) {
        std::cout << "{"; stats_->print(); std::cout << "} HEAP " << shortAddr(stats_);
    } else {
        std::cout << "(moved)";
    }

    if (!state.empty()) {
        std::cout << "  (" << state << ")";
    }
    std::cout << "\n";
}

// Getters
const std::string& CharacterProfile::getName() const { return name_; }
int CharacterProfile::getLevel() const { return level_; }
const Stats& CharacterProfile::getStats() const { return *stats_; }

// Setters with validation
void CharacterProfile::setName(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("CharacterProfile name must not be empty");
    }
    name_ = name;
}

void CharacterProfile::setLevel(int level) {
    if (level <= 0) {
        throw std::invalid_argument("CharacterProfile level must be positive");
    }
    level_ = level;
}