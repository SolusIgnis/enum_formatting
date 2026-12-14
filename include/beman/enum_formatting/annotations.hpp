// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file annotations.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Annotation types and objects proposed for standardization.
 */

#ifndef BEMAN_ENUM_FORMATTING_ANNOTATIONS_HPP
#define BEMAN_ENUM_FORMATTING_ANNOTATIONS_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include <cstddef>
    #include <meta>
    #include <string_view>
    #include <type_traits>
#endif

namespace beman::enum_formatting::inline annotations {
    /**
     * @brief An annotation type specifying a default format specification.
     *
     * @tparam RepresentationCharT The character type used to represent the annotated type for formatting.
     * @tparam FormatSpecifierCharT The character type used by the format specification string (defaults to `char`).
     *
     * @details An annotation object of this type specifies the default format specification used when formatting
     * an annotated type without supplying a format specification in the replacement field. An empty default
     * format specification can be used to opt into formatting without specifying a per-type default.
     *
     * @remark This is a structural type so that its objects can be used as annotations.
     * @note The compile-time format specification is promoted to static storage so that it persists into runtime for evaluation. Because it is accessed as a string view into underlying static storage, the view's validity is not limited by the annotation object's lifetime.
     */
    template<typename RepresentationCharT, typename FormatSpecifierCharT = char>
    struct basic_formatted_with_default {
    private:
        template<typename T, std::size_t N>
        using array_reference_t = T (&)[N];

        template<typename T, std::size_t N>
        using c_array_t = T[N];

        ///@brief The empty string literal as a constexpr character array that hasn't yet decayed into a pointer.
        static constexpr c_array_t<FormatSpecifierCharT, 1> empty_string{};

    public:
        ///@brief The character type used to represent the annotated type for formatting.
        using representation_character_type   = RepresentationCharT;

        ///@brief The character type used by the format specification string.
        using format_specifier_character_type = FormatSpecifierCharT;

        const std::add_pointer_t<const FormatSpecifierCharT> please_use_other_door; ///< @internal
        std::size_t do_not_enter;                                                   ///< @internal

        ///@brief Constructs an annotation from a null-terminated character array.
        template<std::size_t N>
        consteval explicit basic_formatted_with_default(array_reference_t<const FormatSpecifierCharT, N> format_spec)
            : please_use_other_door{std::define_static_string(format_spec)}, do_not_enter{N}
        {}

        ///@brief Constructs an annotation with an empty default format specifier.
        consteval basic_formatted_with_default() : basic_formatted_with_default(empty_string) {}

        ///@brief Views the stored format specification.
        constexpr explicit(false) operator std::basic_string_view<FormatSpecifierCharT>() const
        {
            return {please_use_other_door, do_not_enter - 1};
        }

        ///@brief Compares two `basic_formatted_with_default` annotations by format specification value.
        friend constexpr bool operator==(const basic_formatted_with_default& lhs, const basic_formatted_with_default& rhs)
        {
            return std::basic_string_view<FormatSpecifierCharT>{lhs} == std::basic_string_view<FormatSpecifierCharT>{rhs};
        }
    };

    /**
     * @fn consteval explicit basic_formatted_with_default::basic_formatted_with_default(array_reference_t<const FormatSpecifierCharT, N> format_spec)
     *
     * @tparam N Array extent including the null terminator.
     *
     * @param format_spec Null-terminated character array containing the default format specification.
     *
     * @details Promotes `format_spec` to static storage.
     */
    /**
     * @overload consteval basic_formatted_with_default::basic_formatted_with_default()
     *
     * @details Delegates to the character-array constructor using an empty c-string.
     */
    /**
     * @fn constexpr explicit(false) basic_formatted_with_default::operator std::basic_string_view<FormatSpecifierCharT>() const
     *
     * @return A `std::basic_string_view<FormatSpecifierCharT>` over the format specification characters.
     */
    /**
     * @fn friend constexpr bool basic_formatted_with_default::operator==(const basic_formatted_with_default& lhs, const basic_formatted_with_default& rhs)
     *
     * @param lhs Left-hand annotation to compare.
     * @param rhs Right-hand annotation to compare.
     *
     * @return `true` if both annotations have equal `std::basic_string_view<FormatSpecifierCharT>` values; otherwise `false`.
     */

    /**
     * @brief A convenience alias specifying `char` as the representation character type.
     *
     * @tparam FormatSpecifierCharT The character type used by the format specification string (defaults to `char`).
     */
    template<typename FormatSpecifierCharT = char>
    using formatted_with_default = basic_formatted_with_default<char, FormatSpecifierCharT>;

    /**
     * @brief A convenience alias specifying `char8_t` as the representation character type.
     *
     * @tparam FormatSpecifierCharT The character type used by the format specification string (defaults to `char`).
     */
    template<typename FormatSpecifierCharT = char>
    using u8formatted_with_default = basic_formatted_with_default<char8_t, FormatSpecifierCharT>;

    ///@brief An annotation object specifying an empty default format specification using `char` representation.
    inline constexpr formatted_with_default formatted{};

    ///@brief An annotation object specifying an empty default format specification using `char8_t` representation.
    inline constexpr u8formatted_with_default u8formatted{};

    ///@brief An annotation type for designating a canonical name when multiple names represent the same entity.
    struct canonical_annotation {};

    ///@brief An annotation object designating a canonical name when multiple names represent the same entity.
    inline constexpr canonical_annotation canonical{};
} // namespace beman::enum_formatting::inline annotations

#endif // BEMAN_ENUM_FORMATTING_ANNOTATIONS_HPP
