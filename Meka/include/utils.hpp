#pragma once

#include <iostream>
#include <format>

#include <core.hpp>

#define KiB(n) n * (1 << 10)  // returns the number of bytes in 'n' KiBs.
#define MiB(n) n * (1 << 20)  // returns the number of bytes in 'n' MiBs.
#define GiB(n) n * (1 << 30)  // returns the number of bytes in 'n' GiBs.
#define TiB(n) n * (1 << 40)  // returns the number of bytes in 'n' TiBs.
#define PiB(n) n * (1 << 50)  // returns the number of bytes in 'n' PiBs.
#define EiB(n) n * (1 << 60)  // returns the number of bytes in 'n' EiBs.

// terminal color
constexpr auto TERM_RESET       = "\033[0m";
constexpr auto TERM_RED         = "\033[31m";
constexpr auto TERM_GREEN       = "\033[32m";
constexpr auto TERM_YELLOW      = "\033[33m";
constexpr auto TERM_BLUE        = "\033[34m";
constexpr auto TERM_MAGENTA     = "\033[35m";
constexpr auto TERM_CYAN        = "\033[36m";
constexpr auto TERM_GRAY        = "\033[90m";
constexpr auto TERM_LRED        = "\033[1;31m";
constexpr auto TERM_LGREEN      = "\033[1;32m";
constexpr auto TERM_LYELLOW     = "\033[1;33m";
constexpr auto TERM_LBLUE       = "\033[1;34m";
constexpr auto TERM_LMAGENTA    = "\033[1;35m";
constexpr auto TERM_LCYAN       = "\033[1;36m";
constexpr auto TERM_BG_RED      = "\033[41m";
constexpr auto TERM_BG_GREEN    = "\033[42m";
constexpr auto TERM_BG_YELLOW   = "\033[43m";
constexpr auto TERM_BG_BLUE     = "\033[44m";
constexpr auto TERM_BG_MAGENTA  = "\033[45m";
constexpr auto TERM_BG_CYAN     = "\033[46m";
constexpr auto TERM_BG_LRED     = "\033[1;41m";
constexpr auto TERM_BG_LGREEN   = "\033[1;42m";
constexpr auto TERM_BG_LYELLOW  = "\033[1;43m";
constexpr auto TERM_BG_LBLUE    = "\033[1;44m";
constexpr auto TERM_BG_LMAGENTA = "\033[1;45m";
constexpr auto TERM_BG_LCYAN    = "\033[1;46m";

// get a typename as a string.
template<typename T> const char* __getTypeName();
#define TYPE_NAME(T) template<> const char* __getTypeName<T>() { return #T; }

// assert if an expression is true, if not stop the program.
#ifdef __DEBUG__
    #define ASSERT(x, ...) {                            \
            if (!(x)) {                                                                                                                 \
                std::cout << "\033[1;31massert [file '"<< __FILE__ << "', line " << __LINE__ << "]: " << __VA_ARGS__ << "\033[0m\n";    \
                __debugbreak();                                                                                                         \
            }                                                                                                                           \
        }
#else
    #define ASSERT(x, ...)
#endif // __DEBUG__

namespace mk {

    // Check if a value of type 'T' is in a container of other values of the same type.
    template<typename _T, typename _Container>
    bool contains(const _T& value, const _Container& c) {
        return std::find(std::begin(c), std::end(c), value) != std::end(c);
    }

    // Check if a value is in a c-style array of other values of the same type.
    template<typename _T, u64 _Size>
    bool contains(const _T& value, const _T (&c)[_Size]) {
        for (u64 i = 0; i < _Size; i++) {
            if (c[i] == value) return true;
        }
        return false;
    }

    // Print text to the console
    template<typename... Args>
    void print(std::format_string<Args...> fmt, Args&&... args) {
        std::cout << std::format(fmt, std::forward<Args>(args)...);
    }
    template<typename... Args>
    void println(std::format_string<Args...> fmt, Args&&... args) {
        std::cout << std::format(fmt, std::forward<Args>(args)...) << '\n';
    }


    // Check if a character is an alphabet
    bool IsAlpha(char _char);

    // Check if a character is a number
    bool IsNum(char _char);

    // Return a string / char with several copies of the character.
    str CharMul(char _char, u32 count);
    str StringMul(str _str, u32 count);

    str formatBytes(u64 bytes);

    // read from a file then return a string from the file comntents.
    str readF(path p);

    // write given string data to a file.
    void writeF(path p, const str& data);

    // Split a string whenever certain characters are found and return a list of those.
    std::vector<str> split(str input, std::initializer_list<char> split_chars = { ' ', '\n', '\t' });
    
    // Returns a combined hash version of the given parameters
    u64 hashVec3(ivec3 in);
    u64 hashVec3(i32 _x, i32 _y, i32 _z);

    // Compose Transform Matrix
    mat4 ComposeMat4(const vec3& t, const vec3& r, const vec3& s);

    // Decompose Transform Matrix
    void DecomposeMat4(vec3& t, vec3& r, vec3& s, mat4& m);

} // mk