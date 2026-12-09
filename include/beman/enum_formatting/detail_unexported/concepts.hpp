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
    template<typename T>
    concept enumeration = std::meta::is_enum_type(^^T);

    template<typename T>
    concept scoped_enum = enumeration<T> && std::meta::is_scoped_enum_type(^^T);

    template<typename T>
    concept enumerable_enum = enumeration<T> && std::meta::is_enumerable_type(^^T);

    template<typename T>
    concept enumerable_scoped_enum = enumerable_enum<T> && scoped_enum<T>;

    template<typename T, typename Annotation>
    concept annotated_with = (!std::meta::annotations_of_with_type(^^T, ^^Annotation).empty());

    template<typename T>
    concept annotated_as_formatted = is_annotated_as_formatted(^^T);
} // namespace beman::enum_formatting::unexported

#endif // BEMAN_ENUM_FORMATTING_UNEXPORTED_CONCEPTS_HPP
