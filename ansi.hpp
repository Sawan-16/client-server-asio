#pragma once

#include <string>
#include <string_view>

namespace ansi {

inline constexpr std::string_view reset = "\x1B[0m";

namespace style {
    inline constexpr std::string_view bold          = "\x1B[1m";
    inline constexpr std::string_view dim           = "\x1B[2m";
    inline constexpr std::string_view italic        = "\x1B[3m";
    inline constexpr std::string_view underline     = "\x1B[4m";
    inline constexpr std::string_view blink         = "\x1B[5m";
    inline constexpr std::string_view inverse       = "\x1B[7m";
    inline constexpr std::string_view strikethrough = "\x1B[9m";

    inline constexpr std::string_view clear         = "\x1b[2K\r";
}

namespace fg {
    
    inline constexpr std::string_view black   = "\x1B[30m";
    inline constexpr std::string_view red     = "\x1B[31m";
    inline constexpr std::string_view green   = "\x1B[32m";
    inline constexpr std::string_view yellow  = "\x1B[33m";
    inline constexpr std::string_view blue    = "\x1B[34m";
    inline constexpr std::string_view magenta = "\x1B[35m";
    inline constexpr std::string_view cyan    = "\x1B[36m";
    inline constexpr std::string_view white   = "\x1B[37m";
    inline constexpr std::string_view default_color = "\x1B[39m";
    constexpr std::string_view cend    = "\x1B[0m";

    // High-intensity (Bright)
    inline constexpr std::string_view bright_black   = "\x1B[90m";
    inline constexpr std::string_view bright_red     = "\x1B[91m";
    inline constexpr std::string_view bright_green   = "\x1B[92m";
    inline constexpr std::string_view bright_yellow  = "\x1B[93m";
    inline constexpr std::string_view bright_blue    = "\x1B[94m";
    inline constexpr std::string_view bright_magenta = "\x1B[95m";
    inline constexpr std::string_view bright_cyan    = "\x1B[96m";
    inline constexpr std::string_view bright_white   = "\x1B[97m";

    inline std::string rgb(unsigned char r, unsigned char g, unsigned char b) {
        return "\x1B[38;2;" + std::to_string(r) + ";" +
               std::to_string(g) + ";" + std::to_string(b) + "m";
    }
} 

namespace bg {

    inline constexpr std::string_view black   = "\x1B[40m";
    inline constexpr std::string_view red     = "\x1B[41m";
    inline constexpr std::string_view green   = "\x1B[42m";
    inline constexpr std::string_view yellow  = "\x1B[43m";
    inline constexpr std::string_view blue    = "\x1B[44m";
    inline constexpr std::string_view magenta = "\x1B[45m";
    inline constexpr std::string_view cyan    = "\x1B[46m";
    inline constexpr std::string_view white   = "\x1B[47m";
    inline constexpr std::string_view default_color = "\x1B[49m";

    inline constexpr std::string_view bright_black   = "\x1B[100m";
    inline constexpr std::string_view bright_red     = "\x1B[101m";
    inline constexpr std::string_view bright_green   = "\x1B[102m";
    inline constexpr std::string_view bright_yellow  = "\x1B[103m";
    inline constexpr std::string_view bright_blue    = "\x1B[104m";
    inline constexpr std::string_view bright_magenta = "\x1B[105m";
    inline constexpr std::string_view bright_cyan    = "\x1B[106m";
    inline constexpr std::string_view bright_white   = "\x1B[107m";

    inline std::string rgb(unsigned char r, unsigned char g, unsigned char b) {
        return "\x1B[48;2;" + std::to_string(r) + ";" +
               std::to_string(g) + ";" + std::to_string(b) + "m";
    }
} 

// // Helper: Wraps text in codes and automatically appends reset
// template <typename... Codes>
// inline std::string paint(std::string_view text, Codes... codes) {
//     std::string out;
//     (out.append(codes), ...);
//     out.append(text);
//     out.append(reset);
//     return out;
// }

}
