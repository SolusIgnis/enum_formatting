// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file meta.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Unexported metafunctions supporting enum stringification and formatting.
 * @internal
 */

#ifndef BEMAN_ENUM_FORMATTING_UNEXPORTED_META_HPP
#define BEMAN_ENUM_FORMATTING_UNEXPORTED_META_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "../annotations.hpp"

    #include <meta>
    #include <string_view>
#endif

namespace beman::enum_formatting::unexported {
    /**
     * @brief `identifier_of`: Obtains the identifier of a reflected entity using a specified character type.
     *
     * @tparam CharT The character type of the identifier obtained (`char` or `char8_t`).
     *
     * @param entity The reflection of the entity whose identifier is obtained.
     *
     * @return The identifier string for `entity` in `CharT`.
     *
     * @pre `CharT` is not `char` or the identifier of `entity` is representable in the ordinary literal encoding.
     *
     * @details This metafunction returns the identifier produced by `std::meta::identifier_of` when `CharT` is `char`,
     * or by `std::meta::u8identifier_of` when `CharT` is `char8_t`.
     *
     * @internal
     */
    template<typename CharT>
        requires std::same_as<CharT, char> || std::same_as<CharT, char8_t>
    consteval auto identifier_of(std::meta::info entity)
    {
        if constexpr (std::same_as<CharT, char8_t>) {
            return std::meta::u8identifier_of(entity);
        } else {
            return std::meta::identifier_of(entity);
        }
    }

    /**
     * @brief `display_string_of`: Obtains the display string of a reflected entity using a specified character type.
     *
     * @tparam CharT The character type of the display string obtained (`char` or `char8_t`).
     *
     * @param entity The reflection of the entity whose display string is obtained.
     *
     * @return The display string string for `entity` in `CharT`.
     *
     * @details This metafunction returns the display string produced by `std::meta::display_string_of` when `CharT` is `char`,
     * or by `std::meta::u8display_string_of` when `CharT` is `char8_t`.
     *
     * @internal
     */
    template<typename CharT>
        requires std::same_as<CharT, char> || std::same_as<CharT, char8_t>
    consteval auto display_string_of(std::meta::info entity)
    {
        if constexpr (std::same_as<CharT, char8_t>) {
            return std::meta::u8display_string_of(entity);
        } else {
            return std::meta::display_string_of(entity);
        }
    }

    /**
     * @brief `identifier_or_display_string_of`: Obtains the identifier or display string of a reflected entity.
     *
     * @tparam CharT The character type of the identifier or display string obtained (`char` or `char8_t`).
     *
     * @param entity The reflection of the entity whose identifier or display string is obtained.
     *
     * @return The identifier or display string for `entity` in `CharT`.
     *
     * @pre `CharT` is not `char`, `entity` has no identifier, or the identifier of `entity` is representable in the ordinary literal encoding.
     *
     * @details This function returns the identifier of the entity if it has one; otherwise, it returns its display string.
     * The character type determines which reflection facilities are used to obtain the result.
     *
     * @internal
     */
    template<typename CharT>
        requires std::same_as<CharT, char> || std::same_as<CharT, char8_t>
    consteval auto identifier_or_display_string_of(std::meta::info entity)
    {
        if (std::meta::has_identifier(entity)) {
            return identifier_of(entity);
        } else {
            return display_string_of(entity);
        }
    }

    /**
     * @brief `is_specialization_of`: Determines whether a reflected entity represents a specialization of a specified primary template.
     *
     * @param candidate The reflection of a type, annotation, variable, or object to test.
     * @param primary_template The reflection of the primary template to match.
     *
     * @return `true` if `candidate` (after normalization) represents a specialization of `primary_template`.
     *
     * @throws std::meta::exception If `primary_template` does not represent a template or represents an alias template, or if `candidate` represents a template.
     *
     * @details This metafunction normalizes annotations, variables, objects, and types to their core, dealiased
     * types representation, stripped of top-level cv and reference qualifiers, checks if that reflected entity
     * has template arguments (i.e., specializes a template), and checks that its template is `primary_template`.
     * 
     * @note Alias templates and partial specializations are not supported as `primary_template` and `candidate` due to limitations of Static Reflection as of C++26.
     *
     * @internal
     */
    consteval bool is_specialization_of(std::meta::info candidate, std::meta::info primary_template)
    {
        if (!std::meta::is_template(primary_template)) {
            throw std::meta::exception("reflection does not represent a template", primary_template);
        } else if (std::meta::is_alias_template(primary_template)) {
            std::string_view display        = std::meta::display_string_of(primary_template);
            std::string_view simple_display = "without the alias";
            if (auto equals_marker = display.find("= "); equals_marker != std::string_view::npos) {
                auto substring = display.substr(equals_marker + 2);
                simple_display = substring.substr(0, substring.find('<'));
            }
            throw std::meta::exception(
                std::string{"reflection does not represent a primary template; try "} + simple_display, primary_template
            );
        } else if (std::meta::is_template(candidate)) {
            throw std::meta::exception(
                "reflection must not represent a template: partial specialization is not currently supported", candidate
            );
        }

        if (std::meta::is_annotation(candidate) || std::meta::is_variable(candidate) || std::meta::is_object(candidate)) {
            candidate = std::meta::type_of(candidate);
        }

        candidate = std::meta::dealias(candidate);

        if (std::meta::is_type(candidate)) {
            candidate = std::meta::remove_cvref(candidate);
        }

        return std::meta::has_template_arguments(candidate) && std::meta::template_of(candidate) == primary_template;
    }

    /**
     * @brief `annotations_of_with_template`: Collects all annotations on a reflected entity that specialize a given template.
     *
     * @param entity The reflection of the entity whose annotations are queried.
     * @param annotation_template The reflection of the primary annotation template to match.
     *
     * @return A container of `std::meta::info` reflections representing matching annotations.
     *
     * @details This metafunction returns a container reflecting the annotations of `entity` with types specializing
     * `annotation_template`, preserving their original order.
     *
     * @internal
     */
    consteval auto annotations_of_with_template(std::meta::info entity, std::meta::info annotation_template)
    {
        auto annotations = std::meta::annotations_of(entity);
        decltype(annotations) results;

        for (auto annotation : annotations) {
            if (is_specialization_of(annotation, annotation_template)) {
                results.push_back(annotation);
            }
        }

        return results;
    }

    /**
     * @brief `is_annotated_for_formatting`: Determines whether a reflected entity has an annotation enabling formatting.
     *
     * @param candidate The reflection of the entity whose annotations are examined.
     *
     * @return `true` if at least one annotation of `candidate` specializes `basic_formatted_with_default`; otherwise, `false`.
     *
     * @details This metafunction checks that at least one annotation on `candidate` is in the `basic_formatted_with_default` annotation family.
     *
     * @internal
     */
    consteval bool is_annotated_for_formatting(std::meta::info candidate)
    {
        return !annotations_of_with_template(candidate, ^^::beman::enum_formatting::annotations::basic_formatted_with_default)
                    .empty();
    }

    /**
     * @brief `enumerators_of_by_tier`: Obtains the enumerators of an enumeration partitioned by priority tier.
     *
     * @param reflected_enumeration The reflection of the enumeration whose enumerators are obtained.
     *
     * @return A sequence of enumerator reflections partitioned by priority tier.
     *
     * @details This metafunction returns a stable partition of the enumerators of the specified enumeration with canonical
     * enumerators preceding non-canonical enumerators.
     *
     * @remark The original declaration order is preserved within each tier.
     *
     * @internal
     *
     * @todo Replace the manual loops with a std::ranges::stable_partition call when that actually works with libstdc++.
     * @todo Add a pass to filter [[deprecated]] enumerators into lower tiers if P3385 gets adopted.
     */
    consteval auto enumerators_of_by_tier(std::meta::info reflected_enumeration)
    {
        auto enumerators = std::meta::enumerators_of(reflected_enumeration);
        decltype(enumerators) partitioned_enumerators;
        for (const auto enumerator : enumerators) {
            if (!std::meta::annotations_of_with_type(enumerator, ^^::beman::enum_formatting::canonical_annotation).empty()) {
                partitioned_enumerators.push_back(enumerator);
            }
        }
        for (const auto enumerator : enumerators) {
            if (std::meta::annotations_of_with_type(enumerator, ^^::beman::enum_formatting::canonical_annotation).empty()) {
                partitioned_enumerators.push_back(enumerator);
            }
        }
        return partitioned_enumerators;
    }
} // namespace beman::enum_formatting::unexported

#endif // BEMAN_ENUM_FORMATTING_UNEXPORTED_META_HPP
