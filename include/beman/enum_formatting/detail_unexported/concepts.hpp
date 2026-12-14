// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file concepts.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Unexported `concept`s supporting enum stringification and formatting.
 * @internal
 */

#ifndef BEMAN_ENUM_FORMATTING_UNEXPORTED_CONCEPTS_HPP
#define BEMAN_ENUM_FORMATTING_UNEXPORTED_CONCEPTS_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "../annotations.hpp"
    #include "meta.hpp"

    #include <meta>
#endif

namespace beman::enum_formatting::unexported {
    /**
     * @brief Determines whether a type is supported by standard identifier-extraction facilities.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if `T` is `char` (supported by `std::meta::identifier_of`) or
     * `char8_t` (supported by `std::meta::u8identifier_of`).
     *
     * @internal
     */
    template<typename T>
    concept identifier_character = std::same_as<T, char> || std::same_as<T, char8_t>;

    /**
     * @brief Determines whether a type is an enumeration type.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if static reflection reports the type is an enumeration.
     *
     * @internal
     */
    template<typename T>
    concept enumeration = std::meta::is_enum_type(^^T);

    /**
     * @brief Determines whether a type is a scoped enumeration type.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if static reflection reports the type is a scoped enumeration.
     *
     * @internal
     */
    template<typename T>
    concept scoped_enum = enumeration<T> && std::meta::is_scoped_enum_type(^^T);

    /**
     * @brief Determines whether a type is an unscoped enumeration type.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if the type satisfies `enumeration` but static reflection reports
     * the type is not a scoped enumeration.
     *
     * @internal
     */
    template<typename T>
    concept unscoped_enum = enumeration<T> && !std::meta::is_scoped_enum_type(^^T);

    /**
     * @brief Determines whether a type is an enumeration type that is enumerable at the point of the check.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if the type satisfies `enumeration` and static reflection reports
     * the type is enumerable.
     *
     * @internal
     */
    template<typename T>
    concept enumerable_enum = enumeration<T> && std::meta::is_enumerable_type(^^T);

    /**
     * @brief Determines whether a type is a scoped enumeration type that is enumerable at the point of the check.
     *
     * @tparam T The type to check.
     *
     * @details This concept is satisfied if the type satisfies both `scoped_enum` and `enumerable_enum`.
     *
     * @internal
     */
    template<typename T>
    concept enumerable_scoped_enum = enumerable_enum<T> && scoped_enum<T>;

    /**
     * @brief Determines whether at least one annotation of a specified type appertains to a type's declaration.
     *
     * @tparam T The type to check.
     * @tparam Annotation The annotation type to match.
     *
     * @details This concept is satisfied if static reflection reports the sequence of annotations of `T` with
     * type `Annotation` is not empty.
     *
     * @internal
     */
    template<typename T, typename Annotation>
    concept annotated_with = (!std::meta::annotations_of_with_type(^^T, ^^Annotation).empty());

    /**
     * @brief Determines whether a type is annotated to enable formatting.
     *
     * @tparam T The type to check.
     * @tparam CharT The character type of the `std::formatter` specialization.
     *
     * @details This concept is satisfied if the type has at if at least one annotation object on `T` specializes
     * `basic_formatted_with_default` with `FormatSpecifierCharT` as its format specifier character type.
     *
     * @internal
     */
    template<typename T, typename FormatSpecifierCharT>
    concept annotated_for_formatting = is_formatting_annotated_for<FormatSpecifierCharT>(^^T);
} // namespace beman::enum_formatting::unexported

#endif // BEMAN_ENUM_FORMATTING_UNEXPORTED_CONCEPTS_HPP
