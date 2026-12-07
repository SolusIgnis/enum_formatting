// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <beman/enum_formatting/config.hpp>

#if BEMAN_ENUM_FORMATTING_USE_MODULES()
import std;
import beman.enum_formatting;
#else
    #include <beman/enum_formatting/enum_formatting.hpp>

    #include <meta>
    #include <print>
#endif

using namespace beman::enum_formatting::annotations;

using beman::enum_formatting::to_string;

enum class rgb_color : std::uint32_t {
    red                   = 0xFF0000,
    orange                = 0xFFA500,
    yellow                = 0xFFFF00,
    green                 = 0x00FF00,
    blue                  = 0x0000FF,
    violet                = 0x800080,
    purple[[= canonical]] = 0x800080,
};

enum class[[= formatted]] ink_color : std::uint8_t {
    cyan = 0,
    magenta,
    yellow,
    black,
};

using cmyk_color = ink_color;

class formats_t {
private:
    static constexpr formatted_with_default binary{"i:#b"};

    enum class[[= binary]] test_enum : std::uint8_t {
        test1 = 1,
        test2,
        test3,
    };

public:
    test_enum test() const { return test_enum::test2; }
};

enum class[[= formatted_with_default("i:#010b")]] byte_t : std::uint8_t {};

int main()
{
    auto byte = static_cast<byte_t>(42);

    std::println("to_string for enumerators and unnamed values of scoped enumerations");
    std::print("\t{}", to_string(rgb_color::red));
    std::print(", {}", to_string(rgb_color::blue));
    std::print(", {}", to_string(rgb_color::yellow));
    std::print(", {}", to_string(rgb_color::violet)); //"purple", the canonical enumerator for this value
    std::println();
    std::print("\t{}", to_string(static_cast<rgb_color>(255)));      //255 = 0x0000FF => "blue"
    std::print(", {}", to_string(static_cast<rgb_color>(0x800080))); //"purple" again
    std::println();
    std::print("\t{}", to_string(static_cast<rgb_color>(42)));
    std::println();
    std::print("\t{}", to_string(static_cast<cmyk_color>(42)));
    std::print(", {}", to_string(static_cast<ink_color>(45)));
    std::println();
    std::println("std::format for scoped enumerations");
    std::println("\t{}", ink_color::cyan);
    std::println("\t{}", static_cast<byte_t>(8));
    std::print("\t{:su}", ink_color::cyan); //"cyan"
    std::print(", {:sq}", ink_color::cyan); //"ink_color::cyan"
    std::print(", {:iu}", ink_color::cyan); //"0"
    std::print(", {:iq}", ink_color::cyan); //"ink_color::0"
    std::println();
    std::print("\t{:su}", byte); //"42"
    std::print(", {:sq}", byte); //"byte_t::42"
    std::print(", {:iu}", byte); //"42"
    std::print(", {:iq}", byte); //"byte_t::42"
    std::println();
    std::print("\t{:s}", ink_color::cyan); //"cyan"
    std::print(", {:i}", ink_color::cyan); //"0"
    std::print(", {}", ink_color::cyan);   //"cyan"
    std::println();
    std::print("\t{:s}", byte); //"byte_t::42"
    std::print(", {:i}", byte); //"42"
    std::print(", {}", byte);   //"0b00101010"
    std::println();
    std::print("\t|{:s:>15}|", byte); //"|     byte_t::42|"
    std::print(", {:iq:4}", byte);    //"byte_t:  42"
    std::print(", {:iq:04}", byte);   //"byte_t:0042"
    std::println();
    std::print("\t|{:>9}::{:i:#04x}|", std::meta::identifier_of(^^decltype(byte)), byte); //"|   byte_t::0x2a|"
    std::print(", |{:>15}|", std::format("{:iq:#04x}", byte));                            //"|   byte_t::0x2a|"
    std::print(", |{0:t:>9}::{0:i:#04x}|", byte);                                         //"|   byte_t::0x2a|"
    std::println();
    std::print("\t{:.1}", ink_color::cyan);   //c
    std::print(", {0:.1}", ink_color::cyan);  //c
    std::print(", {::.1}", ink_color::cyan);  //c
    std::print(", {0::.1}", ink_color::cyan); //c
    std::print(", {:s:.1}", ink_color::cyan); //c
    std::println();
    std::print("\t{}", byte);   //"0b00101010"
    std::print(", {:}", byte);  //"0b00101010"
    std::print(", {::}", byte); //"0b00101010"
    std::println();
    std::print("\t{:s}", byte);  //"byte_t::42"
    std::print(", {:s:}", byte); //"byte_t::42"
    std::print(", {::s}", byte); //"byte_t::42"
    std::println();
    std::print("\t{:i}", byte);  //"42"
    std::print(", {:i:}", byte); //"42"
    std::println();
    std::print("\t{0:sq} ({0:i:#04x})", ink_color::cyan); //"ink_color::cyan (0x00)"
    std::println();
    std::print("\t{0:sq} ({0})", formats_t{}.test()); //"test_enum::test2 (0b10)"
    std::println();
    std::println("std::format for unscoped enumerations");

    enum[[= formatted]] { buffer_size = 1024 };

    std::print("\t{0:sq} = {0:iu}", buffer_size); //implementation defined, e.g.: "main()::<unnamed enum>::buffer_size = 1024"
    std::println();

    enum[[= formatted_with_default("iq:03b")]] flags {
        read   = 1 << 0,
        write  = 1 << 1,
        except = 1 << 2,
    };

    std::print("\t{}", static_cast<flags>(read | except)); //"flags::101"
    std::print(", {:sq}", write);                          //"flags::write"
    std::print(", {:i}", write);                           //"2"
    std::println();

    return 0;
}
