/** @file main.cpp
 *  @brief where the main function defined, not a part of the library
 */

#include "pio/defs.hpp"
#include "pio/instruction_syntax.hpp"

inline constexpr std::size_t SSBits = 1;
using ipio = pio::syntax<SSBits>;

constexpr pio::word_t program[] = {
    ipio::jmp(0x12u, 0u, 0x3u, 0x4u), 
};

int main() {
    return 0;      
}
