// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file string.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Stringification function template proposed for standardization as `std::to_string` overloads.
 */

#ifndef BEMAN_ENUM_FORMATTING_STRING_HPP
#define BEMAN_ENUM_FORMATTING_STRING_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "detail_unexported/concepts.hpp"
    #include "detail_unexported/to_string.hpp"

    #include <string>
#endif

namespace beman::enum_formatting {
    /**
     * @brief `to_string`: Converts a scoped enumeration value to a `std::string`.
     *
     * @tparam E The enumerable scoped enumeration type.
     *
     * @param value The enumeration value to convert.
     *
     * @return A `std::string` representation of `value`.
     *
     * @details If `value` corresponds to one or more declared enumerators, the result is the identifier of the first
     * matching enumerator (ordered by priority tier and then declaration).
     *
     * If `value` does not correspond to a declared enumerator, the result is the underlying value converted to a string
     * and qualified by the enumeration type name.
     *
     * @see std::to_string
     */
    template<unexported::enumerable_scoped_enum E>
    constexpr std::string to_string(E value)
    {
        return unexported::to_string<char>(value);
    }
} // namespace beman::enum_formatting

#endif // BEMAN_ENUM_FORMATTING_STRING_HPP
