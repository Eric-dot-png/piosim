/** @file instruction.hpp
 *  @brief instruction type definition
 */

#pragma once

#include "defs.hpp"
#include "fields.hpp"

#include <tuple>
#include <type_traits>

namespace pio {
    
    template <typename... Ts>
    concept AreInts = (std::is_integral_v<Ts> && ...);

    /** @brief instruction type object.
     *
     *  @tparam Fs fields this instruction has.
     */
    template <typename... Fields>
    requires AreFields<Fields...>
    class instruction_t {
    public:
        // @brief number of fields this instruction has
        static constexpr std::size_t N_FIELDS = sizeof...(Fields);

        // @brief field objects that this instruction uses
        static constexpr std::tuple<Fields...> FIELDS{ };
        
        /** @brief default/word constructor 
         *
         *  @param word word to construct instruction from
         */
        constexpr instruction_t(word_t word=0u) 
            : word_(word)
        { }
    
        /** @brief fieldwise constructor 
         *  
         *  @tparam Vs parameter pack type for the parameter vs. Must match
         *          the number of fields specified above. All types in this 
         *          pack must also be word_t type.
         *
         *  @param vs list of words (matching the number of fields) to populate
         *         each field with
         */
        template <typename... Vs>
        requires (sizeof...(Vs) == N_FIELDS && AreInts<Vs...>)
        constexpr instruction_t(Vs... vs) 
            : instruction_t(0u) 
        { (Fields::rset(word_, vs), ...); }

        /** @brief get operator to access field values
         *
         *  @tparam Index the index of the field to access. Must be less than
         *          the number of fields.
         *
         *  @returns the value contained in the field at position Index.
         */
        template <std::size_t Index>
        requires (Index < N_FIELDS)
        inline constexpr word_t get() const { 
            return get<FIELDS[Index]>(word_); 
        }

        // @brief casting operator to cast this object into a word for storage
        inline constexpr operator word_t() const {
            return word_;
        }

    private:
        word_t word_; ///< internal word held by this object.
    };
    
}; // pio namespace 
