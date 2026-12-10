// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file utility.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Utility function template proposed for standardization.
 */

#ifndef BEMAN_ENUM_FORMATTING_UTILITY_HPP
#define BEMAN_ENUM_FORMATTING_UTILITY_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "detail_unexported/concepts.hpp"

    #include <meta>
#endif

namespace beman::enum_formatting {
    /**
     * @brief `is_enumerated_value`: Determines whether an enumeration value corresponds to a declared enumerator.
     *
     * @tparam E The enumerable enumeration type.
     *
     * @param value The enumeration value to check.
     *
     * @return `true` if `value` corresponds to at least one declared enumerator; otherwise, `false`.
     *
     * @details This metafunction evaluates to `true` if and only if `value` compares equal to the value of at least one
     * enumerator declared by `E`.
     */
    template<unexported::enumerable_enum E>
    bool is_enumerated_value(E value)
    {
        template for (constexpr auto enumerator : std::define_static_array(std::meta::enumerators_of(^^E)))
        {
            if (value == [:enumerator:]) {
                return true;
            }
        }

        return false;
    }
} // namespace beman::enum_formatting

#endif // BEMAN_ENUM_FORMATTING_UTILITY_HPP
