#pragma once

// Common Includes
#include <vector>
#include <array>
#include <memory>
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
#include <concepts>

#include <string>
#include <cstdint>
#include <cstddef>
#include <limits>
#include <cmath>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_CTOR_INIT
#define GLM_ENABLE_EXPERIMENTAL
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

// Constants
static constexpr f64 PI = 3.1415926536;
static constexpr f64 Radian = (2.0f * PI) / 360.0;		// 1 degree in radians (0.01745329252)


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

// template as string
template<typename T> const char* getTypeName();
#define TEMPLATE_NAME(T) template<> const char* getTypeName<T>() { return #T; }

// Assertion
#define m_assert(x, ...) {                                                  \
    if (!(x)) {                                                             \
        std::cout << "\033[1;31massert: " << __VA_ARGS__ << "\033[0m\n";    \
        __debugbreak();                                                     \
    }                                                                       \
}

namespace MK {

    // Check if a value is in a vector of other values of the same type. O(n) time complexity.
    template<typename _T>
    bool in_array(_T test, std::vector<_T> _arr) {
        for (auto _a: _arr) {
            if (_a == test) return true;
        }
        return false;
    }

    // Check if a value is in an initializer_list of other values of the same type. O(n) time complexity.
    template<typename _T>
    bool in_array(_T test, std::initializer_list<_T> _arr) {
        for (auto _a: _arr) {
            if (_a == test) return true;
        }
        return false;
    }

    // Check if a value is in an array of other values of the same type. O(n) time complexity.
    template<typename _T, u64 _Size>
    bool in_array(_T test, std::array<_T, _Size> _arr) {
        for (u64 i = 0; i < _Size; i++) {
            if (_arr[i] == test) return true;
        }
        return false;
    }

    // Check if a character is an alphabet
    bool IsAlpha(char _char);

    // Check if a character is a number
    bool IsNum(char _char);

    // Return a string / char with several copies of the character.
    str CharMul(char _char, u32 count);
    str StringMul(str _str, u32 count);

    // read from a file then create a string from the file comntents.
    str readF(const str& path);

    // write given string data to a file.
    void writeF(const str& path, const str& data);

    // Split a string whenever certain characters are found and return a list of those.
    std::vector<str> split(str input, std::initializer_list<char> split_chars = {' ', '\n', '\t'});

    // Returns a combined hash version of the given parameters
    u64 hashVec3(ivec3 in);
    u64 hashVec3(i32 _x, i32 _y, i32 _z);

    // Compose Transform Matrix
    mat4 ComposeMat4(const vec3& t, const vec3& r, const vec3& s);

    // Decompose Transform Matrix
    void DecomposeMat4(vec3& t, vec3& r, vec3& s, mat4& m);
    
}