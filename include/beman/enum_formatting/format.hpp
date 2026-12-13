// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file format.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief `std::formatter` partial specialization proposed for standardization.
 */

#ifndef BEMAN_ENUM_FORMATTING_FORMAT_HPP
#define BEMAN_ENUM_FORMATTING_FORMAT_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include "annotations.hpp"
    #include "detail_unexported/concepts.hpp"
    #include "detail_unexported/format_specification.hpp"
    #include "detail_unexported/to_string.hpp"

    #include <array>
    #include <charconv>
    #include <cstdint>
    #include <limits>
    #include <meta>
    #include <string>
    #include <string_view>
    #include <utility>

    #include <format>
#endif

/**
 * @brief Formats an annotated enumeration type.
 *
 * @tparam E The enumeration type to format.
 * @tparam CharT The character type used by the format specification.
 *
 * @details This partial specialization enables formatting for enumeration types annotated with any
 * specialization of `beman::enum_formatting::annotations::basic_formatted_with_default` with character
 * types supported by the underlying `std::formatter` for a `std::basic_string_view`.
 *
 * The annotation specifies a default format specification, which applies when the replacement field
 * contains no format specifiers. Any nom-empty format specification supplied at the call site
 * completely replaces the annotated default. Any provided *standard format specification* is forwarded
 * to the formatter for the selected representation.
 *
 * Three representations are supported:
 * - *string* (`s`): The identifier of a matching enumerator, or a pseudo-enumerator representation of
 *   the underlying value if no enumerator matches.
 * - *integer* (`i`): The underlying integral value.
 * - *type* (`t`): The enumeration type name.
 *
 * The *string* and *integer* representations may be *type-qualified* (`q`) or *unqualified* (`u`). If
 * *qualification* is unspecified, the formatter applies the *unspecified* qualification rules for the
 * selected *representation*.
 *
 * An enumeration type may have at most one matching formatting annotation for a given format-specifier
 * character type. Narrow-character and UTF-8 formatting annotations cannot both appertain to the same
 * enumeration type.
 *
 * @note UTF-8 formatting is available only when the standard library supports formatting UTF-8 strings.
 *
 * @remark Validates annotation uniqueness and default format specifications at compile time.
 *
 * @see beman::enum_formatting::basic_formatted_with_default
 * @see std::formatter
 */
template<::beman::enum_formatting::unexported::enumeration E, typename CharT>
    requires ::beman::enum_formatting::unexported::annotated_for_formatting<E>
          && (std::same_as<CharT, char>
#ifdef BEMAN_ENUM_FORMATTING_FEATURE_SUPPORT_UTF8
          ||  std::same_as<CharT, char8_t>
#endif
          )
struct std::formatter<E, CharT>
    : private std::formatter<std::conditional_t<
        !std::meta::annotations_of_with_type(^^E, ^^::beman::enum_formatting::formatted_with_default<CharT>).empty(),
        std::string_view,
#ifdef BEMAN_ENUM_FORMATTING_FEATURE_SUPPORT_UTF8
        std::u8string_view
#else
        std::string_view
#endif
    >, CharT>
    , private std::formatter<std::underlying_type_t<E>, CharT> {
private:
    static consteval auto narrow_format_annotations_of(std::meta::info enumeration)
    {
        return std::meta::annotations_of_with_type(enumeration, ^^::beman::enum_formatting::formatted_with_default<CharT>);
    }

    static consteval bool has_narrow_format_annotations(std::meta::info enumeration)
    {
        return !narrow_format_annotations_of(enumeration).empty();
    }

    static consteval auto narrow_annotation_count(std::meta::info enumeration)
    {
        return narrow_format_annotations_of(enumeration).size();
    }

    static consteval auto utf8_format_annotations_of(std::meta::info enumeration)
    {
        return std::meta::annotations_of_with_type(enumeration, ^^::beman::enum_formatting::u8formatted_with_default<CharT>);
    }

    static consteval bool has_utf8_format_annotations(std::meta::info enumeration)
    {
        return !utf8_format_annotations_of(enumeration).empty();
    }

    static consteval auto utf8_annotation_count(std::meta::info enumeration)
    {
        return utf8_format_annotations_of(enumeration).size();
    }

    consteval
    {
        using namespace std::literals;

        const auto count_to_string = [](auto count) consteval {
            std::array<char, std::numeric_limits<decltype(count)>::digits10 + 2> buffer{};
            auto [ptr, _] = std::to_chars(buffer.begin(), buffer.end(), count);

            return std::string{buffer.begin(), ptr};
        };

        static_assert(
            !(has_narrow_format_annotations(^^E) && has_utf8_format_annotations(^^E)),
            "'"s + ::beman::enum_formatting::unexported::identifier_or_display_string_of<char>(^^E)
                + "' is annotated as both narrow-character formatted and UTF-8 formatted."sv
        );

        static_assert(
            narrow_annotation_count(^^E) <= 1,
            "Only one 'formatted' or 'formatted_with_default' annotation with the same format specifier character type may appertain to a single enumeration type. '"s
                + ::beman::enum_formatting::unexported::identifier_or_display_string_of<char>(^^E) + "' has "sv
                + count_to_string(narrow_annotation_count(^^E)) + "."sv
        );

        static_assert(
            utf8_annotation_count(^^E) <= 1,
            "Only one 'u8formatted' or 'u8formatted_with_default' annotation with the same format specifier character type may appertain to a single scoped enumeration type. '"s
                + ::beman::enum_formatting::unexported::identifier_or_display_string_of<char>(^^E) + "' has "sv
                + count_to_string(utf8_annotation_count(^^E)) + "."sv
        );

#ifndef BEMAN_ENUM_FORMATTING_FEATURE_SUPPORT_UTF8
        static_assert(!has_utf8_format_annotations(^^E), "std::format does not currently support formatting UTF-8 strings.");
#endif
    }

    using format_specification = ::beman::enum_formatting::unexported::format_specification<CharT>;

    using representation_character_type = std::conditional_t<has_narrow_format_annotations(^^E), char, char8_t>;

    /**
     * @brief `format_defaults_t`: Holds the parsed default format specification and its parse context.
     *
     * @internal
     */
    struct format_defaults_t {
        std::basic_format_parse_context<CharT> ctx;
        format_specification spec;

        constexpr format_defaults_t(std::basic_string_view<CharT> specifiers) : ctx{specifiers}, spec{specifiers}
        {
            ctx.advance_to(spec.begin());
        }
    };

    ///@brief Extracts and parses the default format specification from the enumeration's annotation.
    static consteval format_defaults_t get_validated_defaults()
    {
        try {
            if constexpr (has_narrow_format_annotations(^^E)) {
                return {std::meta::extract<::beman::enum_formatting::formatted_with_default<CharT>>(
                    narrow_format_annotations_of(^^E).front()
                )};
            } else {
                return {std::meta::extract<::beman::enum_formatting::u8formatted_with_default<CharT>>(
                    utf8_format_annotations_of(^^E).front()
                )};
            }
        } catch (const std::format_error& error) {
            throw std::format_error(
                "Invalid default format specification annotated onto '"
                + std::string{::beman::enum_formatting::unexported::identifier_or_display_string_of<char>(^^E)}
                + "': " + error.what()
            );
        }
    }

    ///@brief Creates the format string used to prefix a *type-qualified* representation.
    static constexpr auto make_qualification_format_prefix()
        requires std::same_as<CharT, char>
    {
        return std::string_view{"{}::"};
    }
#ifdef BEMAN_ENUM_FORMATTING_FEATURE_SUPPORT_UTF8
    ///@brief Creates the format string used to prefix a *type-qualified* representation.
    static constexpr auto make_qualification_format_prefix()
        requires std::same_as<CharT, char8_t>
    {
        return std::u8string_view{u8"{}::"};
    }
#endif

    ///@brief The selected *representation* used to format an enumeration value.
    enum class representation : std::uint8_t {
        string,  ///< The identifier of a matching enumerator, or a fallback pseudo-enumerator.
        integer, ///< The underlying integral value.
        type,    ///< The enumeration type name.
    } representation_ = representation::string;

    ///@brief The *qualification* applied to a representation.
    enum class qualification : std::uint8_t {
        use_default, ///< Apply the *unspecified* qualification rules for the selected *representation*.
        qualified,   ///< The formatted result is *type-qualified*.
        unqualified, ///< The formatted result is *unqualified*.
    } qualification_ = qualification::use_default;

public:
    ///@brief Parses the format specification and selects the enumeration representation.
    constexpr auto parse(std::basic_format_parse_context<CharT>& caller_ctx)
    {
        auto [default_spec_ctx, default_spec] = get_validated_defaults();

        const auto caller_spec = format_specification{caller_ctx};

        caller_ctx.advance_to(caller_spec.begin());
        default_spec_ctx.advance_to(default_spec.begin());

        auto& active_spec = caller_spec.is_empty() ? default_spec : caller_spec;

        apply_representation(active_spec);
        apply_qualification(active_spec);

        auto& active_ctx = caller_spec.is_empty() ? default_spec_ctx : caller_ctx;

        if (representation_ == representation::string) {
            if constexpr (!std::meta::is_enumerable_type(^^E)) {
                throw std::format_error("String representation is not available for unenumerable types.");
            } else {
                active_ctx.advance_to(std::formatter<std::basic_string_view<CharT>, CharT>::parse(active_ctx));
            }
        } else if (representation_ == representation::integer) {
            active_ctx.advance_to(std::formatter<std::underlying_type_t<E>, CharT>::parse(active_ctx));
        } else if (representation_ == representation::type) {
            active_ctx.advance_to(std::formatter<std::basic_string_view<CharT>, CharT>::parse(active_ctx));
        } else {
            std::unreachable();
        }

        return caller_ctx.begin();
    }

    ///@brief Formats an enumeration value using the selected representation.
    constexpr auto format(E value, auto& ctx) const
    {
        if (representation_ == representation::string) {
            bool qualified_name = qualification_ == qualification::qualified; //Only qualify the name when explicitly requested.
            bool qualified_fallback = qualification_ != qualification::unqualified; //Qualify the fallback by default.

            using ::beman::enum_formatting::unexported::fallback_rule;
            return std::formatter<std::basic_string_view<representation_character_type>, CharT>::format(
                ::beman::enum_formatting::unexported::to_string<representation_character_type>(
                    value, qualified_name, qualified_fallback ? fallback_rule::qualified : fallback_rule::unqualified
                ),
                ctx
            );
        } else if (representation_ == representation::integer) {
            if (qualification_ == qualification::qualified) {
                auto out = ctx.out();

                out = std::format_to(
                    out,
                    make_qualification_format_prefix(),
                    ::beman::enum_formatting::unexported::identifier_or_display_string_of<representation_character_type>(^^E)
                );

                ctx.advance_to(out);
            }
            return std::formatter<std::underlying_type_t<E>, CharT>::format(std::to_underlying(value), ctx);
        } else if (representation_ == representation::type) {
            return std::formatter<std::basic_string_view<representation_character_type>, CharT>::format(
                ::beman::enum_formatting::unexported::identifier_or_display_string_of<representation_character_type>(^^E), ctx
            );
        } else {
            std::unreachable();
        }
    }

private:
    ///@brief Applies the *representation* specified by a parsed format specification.
    constexpr void apply_representation(const format_specification& specification) noexcept
    {
        switch (specification.get_representation()) {
            case format_specification::representation::unspecified:
                //Keep the current value.
                break;
            case format_specification::representation::string:
                representation_ = representation::string;
                break;
            case format_specification::representation::integer:
                representation_ = representation::integer;
                break;
            case format_specification::representation::type:
                representation_ = representation::type;
                break;
        }
    }

    ///@brief Applies the *qualification* specified by a parsed format specification.
    constexpr void apply_qualification(const format_specification& specification) noexcept
    {
        switch (specification.get_qualification()) {
            case format_specification::qualification::unspecified:
                //Keep the current value.
                break;
            case format_specification::qualification::qualified:
                qualification_ = qualification::qualified;
                break;
            case format_specification::qualification::unqualified:
                qualification_ = qualification::unqualified;
                break;
        }
    }
};

/**
 * @fn static consteval format_defaults_t get_validated_defaults()
 *
 * @return The default format specification and its corresponding parse context.
 *
 * @details Extracts the matching formatting annotation and constructs a parse context and
 * `format_specification` from its default format specification. If parsing fails, the resulting
 * `std::format_error` identifies the annotated enumeration type.
 *
 * @throws std::format_error If the annotated default format specification is invalid.
 *
 * @internal
 */
/**
 * @fn static constexpr auto make_qualification_format_prefix() requires std::same_as<CharT, char>
 *
 * @return The format string `{}::`, encoded using `char`.
 *
 * @internal
 */
/**
 * @overload static constexpr auto make_qualification_format_prefix() requires std::same_as<CharT, char8_t>
 *
 * @return The format string `{}::`, encoded using `char8_t`.
 *
 * @internal
 */
/**
 * @fn constexpr auto parse(std::basic_format_parse_context<CharT>& caller_ctx)
 *
 * @param caller_ctx The format parse context containing the caller-supplied format specification.
 *
 * @return An iterator to the end of the parsed format specification.
 *
 * @details Parses the caller-supplied format specification and, when it is empty, uses the default format
 * specification supplied by the enumeration's formatting annotation.
 *
 * The *representation* and *qualification* specified by the active format specification override the
 * corresponding defaults. Any remaining *standard format specification* is parsed by the formatter for the
 * selected representation.
 *
 * @note The *string* representation requires the enumeration type to be enumerable.
 *
 * @throws std::format_error If the format specification is invalid, if the annotated default format specification is invalid, or if *string* representation is specified for a non-enumerable enumeration type.
 */
/**
 * @fn constexpr auto format(E value, auto& ctx) const
 *
 * @param value The enumeration value to format.
 * @param ctx The formatting context receiving the formatted output.
 *
 * @return An iterator past the end of the formatted output.
 *
 * @details Formats `value` according to the *representation* and *qualification* selected by `parse`.
 *
 * For the *string* representation, a matching enumerator is formatted using its identifier. If no enumerator
 * matches, the underlying value is formatted as a pseudo-enumerator. By default, matching enumerator
 * identifiers are *unqualified*, while the fallback pseudo-enumerator is *type-qualified*.
 *
 * For the *integer* representation, the underlying value is formatted. The enumeration type name is prefixed
 * to the formatted value when *type-qualified* qualification is explicitly specified.
 *
 * For the *type* representation, the enumeration type name is formatted.
 *
 * The *standard format specification* is applied by the formatter for the selected representation.
 */
/**
 * @fn constexpr void apply_representation(const format_specification& specification) noexcept
 *
 * @param specification The parsed format specification.
 *
 * @details Updates the current representation when one is explicitly specified. An unspecified
 * representation leaves the current setting unchanged.
 *
 * @internal
 */
/**
 * @fn constexpr void apply_qualification(const format_specification& specification) noexcept
 *
 * @param specification The parsed format specification.
 *
 * @details Updates the current qualification when one is explicitly specified. An unspecified
 * qualification leaves the current setting unchanged.
 *
 * @internal
 */

#endif // BEMAN_ENUM_FORMATTING_FORMAT_HPP
