/** @file instruction_syntax.hpp
 *  @brief provide functions to construct and cast instructions into their 
 *         16 bit word representations. **THESE FUNCTIONS ARE CONSTEXPR**
 */

#pragma once 

#include "instruction.hpp"
#include "instruction_types.hpp"

#include <type_traits>

namespace pio {
 

template <std::size_t SSBits>
struct syntax {
private:
    template <typename I, typename... Vs>
    static constexpr void assert_valid () {
        static_assert(sizeof...(Vs) == I::N_FIELDS - 1,
            "Invalid amount of arguments passed");

        static_assert((std::is_integral_v<Vs> && ...), 
            "Invalid arguments passed. Must be word-castable");
    }
public:
    syntax() = delete;
    syntax(const syntax&) = delete;
    ~syntax() = delete;
    syntax& operator=(const syntax&) = delete;
    
    template <typename... Vs>
    static constexpr word_t jmp(Vs... vs) { 
        assert_valid<instr::jump_t<SSBits>, Vs...>();
        return instr::jump_t<SSBits>(static_cast<word_t>(opcode::JMP), vs...); 
    };
    
    template <typename... Vs>
    static constexpr word_t wait(Vs... vs) {
        return instr::wait_t<SSBits>(static_cast<word_t>(opcode::WAIT), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t in(Vs... vs) {
        return instr::in_t<SSBits>(static_cast<word_t>(opcode::IN), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t out(Vs... vs) {
        return instr::out_t<SSBits>(static_cast<word_t>(opcode::OUT), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t push(Vs... vs) {
        return instr::push_t<SSBits>(static_cast<word_t>(opcode::PUSH), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t pull(Vs... vs) {
        return instr::pull_t<SSBits>(static_cast<word_t>(opcode::PULL), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t mov(Vs... vs) {
        return instr::mov_t<SSBits>(static_cast<word_t>(opcode::MOV), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t irq(Vs... vs) {
        return instr::irq_t<SSBits>(static_cast<word_t>(opcode::IRQ), vs...);
    }
    
    template <typename... Vs>
    static constexpr word_t set(Vs... vs) {
        return instr::set_t<SSBits>(static_cast<word_t>(opcode::SET), vs...);
    }


        // template <typename... Vs>
        // static constexpr word_t jmp(Vs... vs) { 
        //     return instr::jump_t<SSBits>(opcode::JMP, vs...); 
        // };
        //
        // template <typename... Vs>
        // static constexpr word_t wait(Vs... vs) {
        //     return instr::wait_t<SSBits>(opcode::WAIT, vs...);
        // } 
        //
        // template <typename... Vs>
        // static constexpr word_t in(Vs... vs) {
        //     return instr::in_t<SSBits>(opcode::IN, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t out(Vs... vs) {
        //     return instr::out_t<SSBits>(opcode::OUT, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t push(Vs... vs) {
        //     return instr::push_t<SSBits>(opcode::PUSH, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t pull(Vs... vs) {
        //     return instr::pull_t<SSBits>(opcode::PULL, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t mov(Vs... vs) {
        //     return instr::mov_t<SSBits>(opcode::MOV, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t irq(Vs... vs) {
        //     return instr::irq_t<SSBits>(opcode::IRQ, vs...);
        // }
        //
        // template <typename... Vs>
        // static constexpr word_t set(Vs... vs) {
        //     return instr::set_t<SSBits>(opcode::SET, vs...);
        // }
}; // syntax

}; // pio
