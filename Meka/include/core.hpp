#pragma once

// #include <vector>
// #include <array>
// #include <span>
// #include <fstream>
// #include <functional>
// #include <chrono>
// #include <iostream>
// #include <numeric>
// #include <sstream>
// #include <stdlib.h>
// #include <stdio.h>
// #include <charconv>
// #include <stdexcept>
// #include <algorithm>
// #include <variant>
// #include <queue>
// #include <utility>
// #include <unordered_map>
// #include <map>
// #include <thread>
// #include <concepts>
// #include <cstddef>
// #include <limits>

// common standard library includes
#include <cstdint>
#include <cmath>
#include <string>
#include <memory>
#include <filesystem>

// common glm includes
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/quaternion.hpp>


// type aliases
using str   = std::string;
using vstr  = std::string_view;
using path  = std::filesystem::path;
using b8    = bool;
using u8    = uint8_t;
using u16   = uint16_t;
using u32   = uint32_t;
using u64   = uint64_t;
using i8    = int8_t;
using i16   = int16_t;
using i32   = int32_t;
using i64   = int64_t;
using f32   = float;
using f64   = double;
using ivec2 = glm::ivec2;
using ivec3 = glm::ivec3;
using ivec4 = glm::ivec4;
using vec2  = glm::vec2;
using vec3  = glm::vec3;
using vec4  = glm::vec4;
using mat2  = glm::mat2;
using mat3  = glm::mat3;
using mat4  = glm::mat4;
using quat  = glm::quat;

// smart pointer aliases. TODO: this should go into a file I could call 'memory.hpp' probably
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