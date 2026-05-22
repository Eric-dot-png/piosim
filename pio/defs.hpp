/** @file defs.hpp
 *  @brief contains standard definitions
 */

#pragma once

#include <cstdint>

namespace pio {
    // PIO instructions are 16 bits wide
    using word_t = uint16_t;

    inline constexpr std::size_t WORD_SIZE = sizeof(word_t) * 8;

    // The following opcodes increase linearly, as defined in the pdf
    // `pdfs/RP-009085-KB-1-raspberry-pi-pico-c-sdk.pdf` page 67
    enum class opcode {
        JMP,
        WAIT,
        IN,
        OUT,
        PUSH,
        PULL,
        MOV,
        IRQ,
        SET
    };
    
    // The max amount of side-set bits is the total number of shared 
    // delay/side-set bits: 5
    // This concept enforces this for various functions.
    template <std::size_t N>
    concept ValidSideSetAmount = (N <= 5);
};
