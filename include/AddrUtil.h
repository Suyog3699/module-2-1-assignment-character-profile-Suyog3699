#pragma once

#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

// Converts a pointer to a short hex string (last 5 characters).
// This makes memory addresses readable in console output.
// Example: 0x00007FFD3A2B1C80 -> "B1C80"
inline std::string shortAddr(const void* ptr) {
    if (!ptr) return "null ";
    std::ostringstream oss;
    oss << std::hex << std::uppercase << reinterpret_cast<uintptr_t>(ptr);
    std::string full = oss.str();
    return full.length() > 5 ? full.substr(full.length() - 5) : full;
}
