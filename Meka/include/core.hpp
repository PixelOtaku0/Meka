#pragma once

// Common Includes
#include <vector>
#include <array>
#include <span>
#include <fstream>
#include <functional>
#include <filesystem>
#include <chrono>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>
#include <charconv>
#include <stdexcept>
#include <algorithm>
#include <variant>
#include <queue>
#include <utility>
#include <unordered_map>
#include <map>
#include <thread>
#include <concepts>
#include <cstddef>
#include <limits>

#include <cstdint>
#include <cmath>
#include <string>
#include <memory>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/quaternion.hpp>


// Type Aliases

//===> General
using str = std::string;
using path = std::filesystem::path;

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8  = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using f32 = float;
using f64 = double;

using ivec2 = glm::ivec2;
using ivec3 = glm::ivec3;
using ivec4 = glm::ivec4;

using vec2 = glm::vec2;
using vec3 = glm::vec3;
using vec4 = glm::vec4;

using mat2 = glm::mat2;
using mat3 = glm::mat3;
using mat4 = glm::mat4;

using quat = glm::quat;

namespace mk {
    
    // Shared Pointers
    template<typename _T>
    using Ref = std::shared_ptr<_T>;
    
    template<typename _T, typename ... Args>
    Ref<_T> MakeRef(Args... args) {
        return std::make_shared<_T>(args...);
    }
    
    // Weak Pointers
    template<typename _T>
    using WeakRef = std::weak_ptr<_T>;
    
    
    // Unique Pointers
    template<typename _T>
    using Scoped = std::unique_ptr<_T>;
    
    template<typename _T, typename ... Args>
    Scoped<_T> MakeScoped(Args... args) {
        return std::make_unique<_T>(args...);
    }
};


#define KiB(n) n * (1 << 10)  // returns the number of bytes in 'n' KiBs.
#define MiB(n) n * (1 << 20)  // returns the number of bytes in 'n' MiBs.
#define GiB(n) n * (1 << 30)  // returns the number of bytes in 'n' GiBs.
#define TiB(n) n * (1 << 40)  // returns the number of bytes in 'n' TiBs.
#define PiB(n) n * (1 << 50)  // returns the number of bytes in 'n' PiBs.
#define EiB(n) n * (1 << 60)  // returns the number of bytes in 'n' EiBs.

#define TERM_RESET       "\033[0m"
#define TERM_RED         "\033[31m"
#define TERM_GREEN       "\033[32m"
#define TERM_YELLOW      "\033[33m"
#define TERM_BLUE        "\033[34m"
#define TERM_MAGENTA     "\033[35m"
#define TERM_CYAN        "\033[36m"
#define TERM_GRAY        "\033[90m"
#define TERM_LRED        "\033[1;31m"
#define TERM_LGREEN      "\033[1;32m"
#define TERM_LYELLOW     "\033[1;33m"
#define TERM_LBLUE       "\033[1;34m"
#define TERM_LMAGENTA    "\033[1;35m"
#define TERM_LCYAN       "\033[1;36m"
#define TERM_BG_RED      "\033[41m"
#define TERM_BG_GREEN    "\033[42m"
#define TERM_BG_YELLOW   "\033[43m"
#define TERM_BG_BLUE     "\033[44m"
#define TERM_BG_MAGENTA  "\033[45m"
#define TERM_BG_CYAN     "\033[46m"
#define TERM_BG_LRED     "\033[1;41m"
#define TERM_BG_LGREEN   "\033[1;42m"
#define TERM_BG_LYELLOW  "\033[1;43m"
#define TERM_BG_LBLUE    "\033[1;44m"
#define TERM_BG_LMAGENTA "\033[1;45m"
#define TERM_BG_LCYAN    "\033[1;46m"

// get a typename as a string.
template<typename T> const char* __getTypeName();
#define TYPE_NAME(T) template<> const char* __getTypeName<T>() { return #T; }

// assert if an expression is true, if not stop the program.
#ifdef __DEBUG__
    #define ASSERT(x, ...) {                                                                                                        \
        if (!(x)) {                                                                                                                 \
            std::cout << "\033[1;31massert [file '"<< __FILE__ << "', line " << __LINE__ << "]: " << __VA_ARGS__ << "\033[0m\n";    \
            __debugbreak();                                                                                                         \
        }                                                                                                                           \
    }
#else
    #define ASSERT(x, ...)
#endif // __DEBUG__