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

    consteval bool is_annotated_for_formatting(std::meta::info candidate)
    {
        return !annotations_of_with_template(candidate, ^^::beman::enum_formatting::annotations::basic_formatted_with_default)
                    .empty();
    }

    consteval auto enumerators_of_by_tier(std::meta::info reflected_enumeration)
    {
        ///@todo Replace this with a std::ranges::stable_partition call when that actually works with libstdc++.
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
