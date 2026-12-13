// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
/**
 * @file format_specification.hpp
 * @version 0.1.0
 * @date December 8, 2026
 *
 * @brief Format specification parser.
 * @internal
 */

#ifndef BEMAN_ENUM_FORMATTING_UNEXPORTED_FORMAT_SPECIFICATION_HPP
#define BEMAN_ENUM_FORMATTING_UNEXPORTED_FORMAT_SPECIFICATION_HPP

#ifndef BEMAN_ENUM_FORMATTING_INCLUDED_FROM_INTERFACE_UNIT
    #include <concepts>
    #include <cstdint>
    #include <format>
    #include <ranges>
    #include <string_view>
    #include <type_traits>
    #include <utility>
#endif

namespace beman::enum_formatting::unexported {
    /**
     * @brief Provides shared vocabulary for format specification parsing.
     *
     * @details Defines the signals used to control input consumption and the states used by the parser.
     *
     * @remark Holds enumerations inherited privately by `format_specification` so non-template definitions are shared across instantiations.
     *
     * @internal
     */
    class format_specification_base {
    protected:
        /**
         * @brief Signals whether the parser advances past the current format specifier character.
         * @internal
         */
        enum class consumption_signal : std::uint8_t {
            retain,  ///< Retains the current character for subsequent processing.
            consume, ///< Consumes the current character from the remaining specifier view.
        };

        /**
         * @brief Represents the states of the format specification parser.
         * @internal
         */
        enum class parser_state : std::uint8_t {
            initialized,            ///< The parser has not yet recognized any characters.
            leading_delimiter,      ///< A leading format delimiter has been recognized.
            valid_representation,   ///< A valid representation specifier has been recognized.
            invalid_representation, ///< The current character is not a valid representation specifier.
            valid_qualification,    ///< A valid qualification specifier has been recognized.
            invalid_qualification,  ///< The current character is not a valid qualification specifier.
            unexpected_specifier,   ///< An unexpected character follows a qualification specifier.
            ready_to_forward,       ///< The remaining format specification is ready for forwarding.
            empty,                  ///< An empty format specification has been recognized.
            done,                   ///< Parsing is complete.
        };
    };

    /**
     * @brief Represents the parsed components of an enumeration format specification.
     *
     * @tparam CharT The character type of the format specification string.
     *
     * @details A `format_specification` object records the requested *representation* and type *qualification*, if
     * specified, and provides access to the unconsumed portion of the format specification.
     *
     * The *representation* may be an enumerator name *string* (`s`), an underlying *integer* value (`i`), or an
     * enumeration *type* name (`t`). Type *qualification* may be explicitly specified (`q` or `u`) for *string*
     * or *integer* representations or left unspecified for the formatter to determine.
     *
     * Any remaining *standard format specification* is retained for forwarding to the representation formatter.
     *
     * @internal
     */
    template<typename CharT>
    class format_specification : private format_specification_base {
    public:
        /**
         * @brief Indicates the *representation* specified by a format specification.
         * @internal
         */
        enum class representation : std::uint8_t {
            unspecified, ///< No *representation* specifier was supplied.
            string,      ///< The *representation* is *string*.
            integer,     ///< The *representation* is *integer*.
            type,        ///< The *representation* is *type*.
        };

        /**
         * @brief Indicates the type *qualification* specified by a format specification.
         * @internal
         */
        enum class qualification : std::uint8_t {
            unspecified, ///< No *qualification* specifier was supplied.
            qualified,   ///< The result uses a *type-qualified* name.
            unqualified, ///< The result uses an *unqualified* name.
        };

    private:
        static constexpr CharT format_terminator = '}';
        static constexpr CharT format_delimiter  = ':';

        static constexpr CharT string_specifier  = 's';
        static constexpr CharT integer_specifier = 'i';
        static constexpr CharT type_specifier    = 't';

        static constexpr CharT qualified_specifier   = 'q';
        static constexpr CharT unqualified_specifier = 'u';

        std::basic_string_view<CharT> specifiers_;

        parser_state state_            = parser_state::initialized;
        representation representation_ = representation::unspecified;
        qualification qualification_   = qualification::unspecified;

    public:
        ///@brief Constructs a parser from a format specification.
        constexpr explicit format_specification(std::basic_string_view<CharT> specifiers) : specifiers_{specifiers}
        {
            while (!specifiers_.empty() && state_ != parser_state::done && state_ != parser_state::empty) {
                if (transition_state(evaluate_specifier(specifiers_)) == consumption_signal::consume) {
                    specifiers_.remove_prefix(1);
                }
            }
        }

        ///@brief Constructs a parser from a standard format parse context.
        constexpr explicit format_specification(const std::basic_format_parse_context<CharT>& ctx)
            : format_specification(std::basic_string_view<CharT>{ctx.begin(), ctx.end()})
        {}

        ///@brief Reports whether the format specification is empty.
        [[nodiscard]] constexpr bool is_empty() const noexcept { return state_ == parser_state::empty; }

        ///@brief Returns an iterator to the beginning of the unconsumed format specification.
        [[nodiscard]] constexpr auto begin() const noexcept { return specifiers_.begin(); }

        ///@brief Returns an iterator to the end of the unconsumed format specification.
        [[nodiscard]] constexpr auto end() const noexcept { return specifiers_.end(); }

        ///@brief Returns the specified *representation*.
        [[nodiscard]] constexpr representation get_representation() const noexcept { return representation_; }

        ///@brief Returns the specified *qualification*.
        [[nodiscard]] constexpr qualification get_qualification() const noexcept { return qualification_; }

    private:
        ///@brief Updates the parser state and determines whether to consume the current character.
        [[nodiscard]] constexpr consumption_signal transition_state(parser_state next_state) noexcept
        {
            const auto old_state = std::exchange(state_, next_state);

            using enum parser_state;
            using enum consumption_signal;

            switch (state_) {
                case invalid_representation:
                    [[fallthrough]];
                case invalid_qualification:
                    [[fallthrough]];
                case unexpected_specifier:
                    [[fallthrough]];
                case empty:
                    [[fallthrough]];
                case done:
                    return retain;
                case ready_to_forward:
                    return (old_state == invalid_representation || old_state == leading_delimiter) ? retain : consume;
                default:
                    return consume;
            }
        }

        ///@brief Evaluates the current input according to the parser state.
        [[nodiscard]] constexpr parser_state evaluate_specifier(std::basic_string_view<CharT> specifiers)
        {
            using enum parser_state;
            switch (state_) {
                case initialized:
                    return handle_state_initialized(specifiers);
                case leading_delimiter:
                    return handle_state_leading_delimiter(specifiers);
                case valid_representation:
                    return handle_state_valid_representation(specifiers);
                case invalid_representation:
                    return handle_state_invalid_representation(specifiers);
                case valid_qualification:
                    return handle_state_valid_qualification(specifiers);
                case invalid_qualification:
                    return handle_state_invalid_qualification(specifiers);
                case unexpected_specifier:
                    return handle_state_unexpected_specifier(specifiers);
                case ready_to_forward:
                    return handle_state_ready_to_forward(specifiers);
                default:
                    std::unreachable();
            }
        }

        ///@brief Evaluates the first character of a format specification.
        [[nodiscard]] constexpr parser_state handle_state_initialized(std::basic_string_view<CharT> specifiers) noexcept
        {
            if (specifiers.starts_with(format_terminator)) {
                return parser_state::empty;
            } else if (specifiers.starts_with(format_delimiter)) {
                return parser_state::leading_delimiter;
            } else if (match_representation_specifier(specifiers)) {
                return parser_state::valid_representation;
            } else {
                return parser_state::invalid_representation;
            }
        }

        ///@brief Handles a format specification beginning with a delimiter.
        [[nodiscard]] constexpr parser_state handle_state_leading_delimiter(std::basic_string_view<CharT> specifiers) noexcept
        {
            if (specifiers.starts_with(format_terminator)) {
                return parser_state::empty;
            } else {
                return parser_state::ready_to_forward;
            }
        }

        ///@brief Handles a recognized *representation* specifier.
        [[nodiscard]] constexpr parser_state handle_state_valid_representation(std::basic_string_view<CharT> specifiers)
        {
            if (specifiers.starts_with(format_terminator)) {
                return parser_state::done;
            } else if (specifiers.starts_with(format_delimiter)) {
                return parser_state::ready_to_forward;
            } else if (representation_ == representation::type) {
                throw std::format_error("Qualification specifier ('q' or 'u') is invalid for type representation ('t').");
            } else if (match_qualification_specifier(specifiers)) {
                return parser_state::valid_qualification;
            } else {
                return parser_state::invalid_qualification;
            }
        }

        ///@brief Validates the character following a *qualification* specifier.
        [[nodiscard]] constexpr parser_state handle_state_valid_qualification(std::basic_string_view<CharT> specifiers) noexcept
        {
            if (specifiers.starts_with(format_terminator)) {
                return parser_state::done;
            } else if (specifiers.starts_with(format_delimiter)) {
                return parser_state::ready_to_forward;
            } else {
                return parser_state::unexpected_specifier;
            }
        }

        ///@brief Determines whether an unrecognized initial character is part of the *standard format specification* or an invalid *representation* specifier.
        [[nodiscard]] constexpr parser_state handle_state_invalid_representation(std::basic_string_view<CharT> specifiers)
        {
            if (specifiers.substr(0, specifiers.find(format_terminator)).contains(format_delimiter)) {
                throw std::format_error(
                    "Invalid representation specifier: expected 's' for enumerator name string, 'i' for underlying integral type, or 't' for enumeration type name."
                );
            } else {
                return parser_state::ready_to_forward;
            }
        }

        ///@brief Rejects an unrecognized *qualification* specifier.
        [[noreturn]] constexpr parser_state
            handle_state_invalid_qualification([[maybe_unused]] std::basic_string_view<CharT> specifiers)
        {
            throw std::format_error("Invalid qualification specifier: expected 'q' for qualified or 'u' for unqualified.");
        }

        ///@brief Rejects an unexpected character following a *qualification* specifier.
        [[noreturn]] constexpr parser_state
            handle_state_unexpected_specifier([[maybe_unused]] std::basic_string_view<CharT> specifiers)
        {
            throw std::format_error("Expected ':' delimiter or closing '}' after qualification specifier ('q' or 'u').");
        }

        ///@brief Completes parsing after the custom format specifiers.
        [[nodiscard]] constexpr parser_state
            handle_state_ready_to_forward([[maybe_unused]] std::basic_string_view<CharT> specifiers) noexcept
        {
            return parser_state::done;
        }

        ///@brief Recognizes and records a specified *representation*.
        [[nodiscard]] constexpr bool match_representation_specifier(std::basic_string_view<CharT> specifiers) noexcept
        {
            if (specifiers.starts_with(string_specifier)) {
                representation_ = representation::string;
                return true;
            } else if (specifiers.starts_with(integer_specifier)) {
                representation_ = representation::integer;
                return true;
            } else if (specifiers.starts_with(type_specifier)) {
                representation_ = representation::type;
                return true;
            } else {
                return false;
            }
        }

        ///@brief Recognizes and records a specified *qualification*.
        [[nodiscard]] constexpr bool match_qualification_specifier(std::basic_string_view<CharT> specifiers) noexcept
        {
            if (specifiers.starts_with(qualified_specifier)) {
                qualification_ = qualification::qualified;
                return true;
            } else if (specifiers.starts_with(unqualified_specifier)) {
                qualification_ = qualification::unqualified;
                return true;
            } else {
                return false;
            }
        }
    };

    /**
     * @fn constexpr explicit format_specification::format_specification(std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers The input character range to parse, beginning with a format specification and optional closing brace.
     *
     * @details Parses the *representation* and *qualification* specifiers, retaining any remaining *standard
     * format specification* for forwarding to the representation formatter.
     *
     * @throws std::format_error If the custom format specification contains an invalid or unexpected specifier.
     */
    /**
     * @overload constexpr explicit format_specification::format_specification(const std::basic_format_parse_context<CharT>& ctx)
     *
     * @param ctx The format parse context containing the format specification.
     *
     * @details Delegates to the string-view constructor using the remaining input in `ctx`.
     *
     * @throws std::format_error If the custom format specification contains an invalid or unexpected specifier.
     */
    /**
     * @fn constexpr bool format_specification::is_empty() const noexcept
     *
     * @return `true` if the `format_specification` contains no specifiers; otherwise, `false`.
     */
    /**
     * @fn constexpr auto format_specification::begin() const noexcept
     *
     * @return An iterator to the first unconsumed character.
     */
    /**
     * @fn constexpr auto format_specification::end() const noexcept
     *
     * @return An iterator past the last character of the remaining format specification.
     */
    /**
     * @fn constexpr representation format_specification::get_representation() const noexcept
     *
     * @return The parsed *representation*, or `representation::unspecified` if none was supplied.
     */
    /**
     * @fn constexpr qualification format_specification::get_qualification() const noexcept
     *
     * @return The parsed *qualification*, or `qualification::unspecified` if none was supplied.
     */
    /**
     * @fn constexpr consumption_signal format_specification::transition_state(parser_state next_state) noexcept
     *
     * @param next_state The destination state.
     *
     * @return The `consumption_signal` for the current character.
     *
     * @remark Some transitions retain the current character so that it can be processed again or forwarded as part of the standard format specification.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::evaluate_specifier(std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers The remaining format specification.
     *
     * @return The destination `parser_state`.
     *
     * @details Dispatches to the handler associated with the current parser state.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_initialized(std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers The remaining format specification.
     *
     * @return `empty` if the remaining specification terminates immediately, `leading_delimiter` if it begins with a delimiter, `valid_representation` if it begins with a recognized *representation* specifier, or `invalid_representation` otherwise.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_leading_delimiter(std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers The remaining format specification.
     *
     * @return `empty` if the remaining specification terminates immediately; otherwise, `ready_to_forward`.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_valid_representation(std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers The remaining format specification.
     *
     * @return `done` if the remaining specification terminates immediately, `ready_to_forward` if it begins with a delimiter, `valid_qualification` if it begins with a recognized *qualification* specifier, or `invalid_qualification` otherwise.
     *
     * @throws std::format_error If a *qualification* specifier is encountered after a *type* representation.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_valid_qualification(std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers The remaining format specification.
     *
     * @return `done` if the remaining specification terminates immediately, `ready_to_forward` if it begins with a delimiter, or `unexpected_specifier` otherwise.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_invalid_representation(std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers The remaining format specification.
     *
     * @return `ready_to_forward` if no format delimiter occurs before the closing brace or end-of-range, indicating that the format specification is treated as a *standard format specification* for the default representation.
     *
     * @throws std::format_error If a delimiter occurs before the closing brace or end-of-range, indicating an invalid *representation* specifier.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_invalid_qualification([[maybe_unused]] std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers [Ignored] The remaining format specification.
     *
     * @throws std::format_error An invalid *qualification* specifier was previously encountered.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_unexpected_specifier([[maybe_unused]] std::basic_string_view<CharT> specifiers)
     *
     * @param specifiers [Ignored] The remaining format specification.
     *
     * @throws std::format_error A character other than a delimiter or closing brace followed a *qualification* specifier.
     *
     * @internal
     */
    /**
     * @fn constexpr parser_state format_specification::handle_state_ready_to_forward([[maybe_unused]] std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers [Ignored] The remaining format specification.
     *
     * @return `done`.
     *
     * @internal
     */
    /**
     * @fn constexpr bool format_specification::match_representation_specifier(std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers The remaining format specification.
     *
     * @return `true` if the first character of the remaining specification is `s`, `i`, or `t`; otherwise, `false`.
     *
     * @internal
     */
    /**
     * @fn constexpr bool format_specification::match_qualification_specifier(std::basic_string_view<CharT> specifiers) noexcept
     *
     * @param specifiers The remaining format specification.
     *
     * @return `true` if the first character of the remaining specification is `q` or `u`; otherwise, `false`.
     *
     * @internal
     */
} // namespace beman::enum_formatting::unexported

#endif // BEMAN_ENUM_FORMATTING_UNEXPORTED_FORMAT_SPECIFICATION_HPP
