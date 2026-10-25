#pragma once

#include <iostream>
#include <format>

#include <core.hpp>
#include <systems/log.hpp>

#define KiB(n) n * (1 << 10)  // returns the number of bytes in 'n' KiBs.
#define MiB(n) n * (1 << 20)  // returns the number of bytes in 'n' MiBs.
#define GiB(n) n * (1 << 30)  // returns the number of bytes in 'n' GiBs.
#define TiB(n) n * (1 << 40)  // returns the number of bytes in 'n' TiBs.
#define PiB(n) n * (1 << 50)  // returns the number of bytes in 'n' PiBs.
#define EiB(n) n * (1 << 60)  // returns the number of bytes in 'n' EiBs.

// get a typename as a string.
template<typename T> const char* __getTypeName();
#define TYPE_NAME(T) template<> const char* __getTypeName<T>() { return #T; }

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