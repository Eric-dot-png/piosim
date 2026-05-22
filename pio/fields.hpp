/** @file fields.hpp
 *  @brief field type definition, and fields used by PIO instructions
 *
 *  @details 
 *
 *   Provides functions to use masks to access pio instruction fields.
 *   The pio instructions follow the Version 0, RP2040 encoding.
 *
 *   For example, the jump instruction is outlined as 
 * 
 *
 *   See the pdf `pdfs/RP-009085-KB-1-raspberry-pi-pico-c-sdk.pdf`, pg 67
 *   for more information.
 */

#pragma once

#include "defs.hpp"

#include <algorithm>
#include <concepts>
#include <string_view>

namespace pio {
    
    template <std::size_t N>
    struct fixed_string_t {
        unsigned char data[N];
    
        /** @brief constructor
         *
         *  @param str string literal
         */
        constexpr fixed_string_t(const char (&str)[N]) {
            std::copy_n(str, N, data);
        }

        constexpr operator std::string_view() const {
            return {data, N - 1};
        }
    };

    /*************************************************************************/
    /*  Field Type and Related                                               */
    /*************************************************************************/
    
    /** @brief field structure used to encapsolate masking logic used in 
     *         instructions. 
     */
    template <std::size_t Bitcount, std::size_t Offset>
    struct field_t {
        static_assert(Bitcount <= WORD_SIZE, 
            "Bitcount must be less than or equal to the word size."
        );
        static_assert(Offset < WORD_SIZE,
            "Offset must be less than the word size"
        );

        static constexpr auto mask     = (1u << Bitcount) - 1u;

        static inline constexpr word_t get(word_t word) {
            return (word & mask) >> Offset;
        }

        static inline constexpr word_t set(word_t word, word_t value) {
            return ((value << Offset) & mask) & word;
        }

        static inline constexpr void rset(word_t& word, word_t value) {
            word = set(word, value);
        }
    };
        
    template <typename T>
    struct is_field_t : std::false_type { };

    template <std::size_t B, std::size_t O>
    struct is_field_t<field_t<B,O>> : std::true_type { };

    template <typename T>
    concept IsField = is_field_t<T>::value;
    
    template <typename... Ts>
    concept AreFields = (is_field_t<Ts>::value && ...);

    /*************************************************************************/
    /*  Field Type Declarations                                              */
    /*************************************************************************/
   
    using opcode_field_t = field_t<3, 13>;
    
    template <std::size_t SideSetBits>
    requires ValidSideSetAmount<SideSetBits>
    using delay_field_t = field_t<5 - SideSetBits, 8 + SideSetBits>;
    
    template <std::size_t SideSetBits>
    requires ValidSideSetAmount<SideSetBits>
    using sideset_field_t = field_t<SideSetBits, 8>;
    
    using condition_field_t = field_t<3, 5>;
    
    using pol_field_t = field_t<1, 7>;
    
    using wait_source_field_t = field_t<2, 5>;
    
    using source1_field_t = condition_field_t;
    
    using destination_field_t = condition_field_t;
    
    using push_or_pull_field_t = field_t<1, 7>;
    
    using lff_field_t = field_t<1, 6>;
    
    using blk_field_t = field_t<1, 5>;
    
    using lfe_field_t = lff_field_t;
    
    using clr_field_t = lff_field_t;
    
    using wait_field_t = blk_field_t;
    
    using address_field_t = field_t<4, 0>;
    
    using index_field_t = address_field_t;
    
    using bitcount_field_t = address_field_t;
    
    using op_field_t = field_t<2, 3>;
    
    using source2_field_t = field_t<3, 0>;
    
    using data_field_t = address_field_t;
};
