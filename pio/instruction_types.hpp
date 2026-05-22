/** @file instruction_types.hpp
 *  @brief include instruction types for each opcode 
 */

#pragma once 

#include "fields.hpp"
#include "instruction.hpp"

namespace pio {
 
    namespace instr {
        template <std::size_t SSBits, typename... Fs>
        using base_t = instruction_t<opcode_field_t, delay_field_t<SSBits>, 
            sideset_field_t<SSBits>, Fs...
        >;

        template <std::size_t SSBits>
        using unk_t = base_t<SSBits>;

        template <std::size_t SSBits>
        using jump_t = base_t<SSBits, condition_field_t, address_field_t>;

        template <std::size_t SSBits>
        using wait_t = base_t<SSBits, pol_field_t, wait_source_field_t, 
            index_field_t
        >;

        template <std::size_t SSBits>
        using in_t = base_t<SSBits, source1_field_t, bitcount_field_t>;

        template <std::size_t SSBits>
        using out_t = base_t<SSBits, destination_field_t, bitcount_field_t>;

        template <std::size_t SSBits>
        using push_t = base_t<SSBits, push_or_pull_field_t, lff_field_t, 
              blk_field_t, bitcount_field_t
        >;

        template <std::size_t SSBits>
        using pull_t = base_t<SSBits, push_or_pull_field_t, lfe_field_t, 
            blk_field_t, bitcount_field_t 
        >;

        template <std::size_t SSBits>
        using mov_t = base_t<SSBits, destination_field_t, op_field_t, 
           source2_field_t 
        >;

        template <std::size_t SSBits>
        using irq_t = base_t<SSBits, clr_field_t, wait_field_t, index_field_t>;

        template <std::size_t SSBits>
        using set_t = base_t<SSBits, destination_field_t, data_field_t>;
    }; // instr namespace
       
}; // pio namespace
