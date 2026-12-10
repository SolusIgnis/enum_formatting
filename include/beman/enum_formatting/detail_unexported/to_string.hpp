// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file to_string.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Unexported enum stringification helper function templates.
 * @internal
 */

#ifndef BEMAN_ENUM_FORMATTING_UNEXPORTED_TO_STRING_HPP
#define BEMAN_ENUM_FORMATTING_UNEXPORTED_TO_STRING_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "../annotations.hpp"
    #include "concepts.hpp"
    #include "meta.hpp"

    #include <algorithm>
    #include <cstdint>
    #include <functional>
    #include <meta>
    #include <string>
    #include <utility>
#endif

namespace beman::enum_formatting::unexported {
    /**
     * @brief `str_convert`: Converts a narrow string into a string of the target character type.
     *
     * @tparam TargetCharT The character type of the resulting string.
     *
     * @param narrow The narrow string to convert.
     *
     * @return A `std::basic_string<TargetCharT>` containing converted characters from `narrow`.
     *
     * @details This function constructs a string of `TargetCharT` by converting each character of `narrow`
     * using `static_cast`. The resulting string has the same number of characters as the input string.
     *
     * @internal
     */
    template<typename TargetCharT>
    constexpr auto str_convert(const std::string& narrow)
    {
        std::basic_string<TargetCharT> result;
        result.reserve(narrow.size());

        for (auto character : narrow) {
            result.push_back(static_cast<TargetCharT>(character));
        }

        return result;
    }

    /**
     * @brief `str_convert<char>`: Returns the narrow string without character conversion.
     *
     * @param narrow Narrow string to return.
     * @return A copy of `narrow`.
     *
     * @details Avoids unnecessary element-by-element copying/casting when `TargetCharT` is already `char`.
     *
     * @internal
     */
    template<>
    constexpr auto str_convert<char>(const std::string& narrow)
    {
        return narrow;
    }

    /**
     * @brief `fallback_rule`: Specifies `to_string`'s fallback behavior when an enumeration value does not match any declared enumerator.
     *
     * @details Controls whether unenumerated values produce an empty string or fall back to a numeric representation and whether or not that representation is type-qualified.
     *
     * @internal
     */
    enum class fallback_rule : std::uint8_t {
        empty,       ///< Produces an empty string.
        qualified,   ///< Type-qualifies the underlying value.
        unqualified, ///< Produces only the characters of the underlying value.
    };

    /**
     * @brief `to_string`: Converts an enumeration value to a string.
     *
     * @tparam CharT The character type of the resulting string (`char` or `char8_t`).
     * @tparam E The enumerable enumeration type.
     *
     * @param value The enumeration value to convert.
     * @param use_qualified_name Whether to type-qualify a matching enumerator name.
     * @param fallback The fallback rule to apply when no matching enumerator is found.
     *
     * @return A `std::basic_string<CharT>` representing `value` as an enumerator name, a pseudo-enumerator string, or an empty string.
     * @details This function returns the identifier of a matching enumerator, optionally type-qualified according
     * to `use_qualified_name`.
     *
     * If no matching enumerator is found, the function applies the specified `fallback` rule. The `empty` rule
     * produces an empty string, the `qualified` rule produces the underlying value qualified by the enumeration
     * type name, and the `unqualified` rule produces the underlying value without qualification.
     *
     * Matching enumerators are considered in canonical tier order, with canonical enumerators preceding
     * non-canonical enumerators. The original declaration order is preserved within each tier.
     *
     * @internal
     */
    template<typename CharT, unexported::enumerable_enum E>
        requires std::same_as<CharT, char> || std::same_as<CharT, char8_t>
    constexpr std::basic_string<CharT>
        to_string(E value, bool use_qualified_name = false, fallback_rule fallback = fallback_rule::qualified)
    {
        constexpr auto scope_operator = std::invoke([] consteval {
            if constexpr (std::same_as<CharT, char8_t>) {
                return u8"::";
            } else {
                return "::";
            }
        });

        (void)
            use_qualified_name; //GCC 16.2 warns "unused-but-set-parameter" because it can't see the branch below when the expansion statement is empty (i.e., `E` declares no enumerators).
        template for (constexpr auto enumerator : std::define_static_array(enumerators_of_by_tier(^^E)))
        {
            if (value == [:enumerator:]) {
                if (use_qualified_name) {
                    return std::basic_string<CharT>{} + identifier_or_display_string_of<CharT>(^^E) + scope_operator
                         + identifier_of<CharT>(enumerator);
                } else {
                    return std::basic_string<CharT>{identifier_of<CharT>(enumerator)};
                }
            }
        }

        if (fallback == fallback_rule::empty) {
            return {};
        } else if (fallback == fallback_rule::qualified) {
            return std::basic_string<CharT>{} + identifier_or_display_string_of<CharT>(^^E) + scope_operator
                 + str_convert<CharT>(std::to_string(std::to_underlying(value)));
        } else {
            return str_convert<CharT>(std::to_string(std::to_underlying(value)));
        }
    }
} // namespace beman::enum_formatting::unexported

#endif // BEMAN_ENUM_FORMATTING_UNEXPORTED_TO_STRING_HPP
