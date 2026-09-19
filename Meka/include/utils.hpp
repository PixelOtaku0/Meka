#pragma once

#include <core.hpp>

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

    // Dump struct
    namespace Dump {

        struct FieldColor {
            u64 size            = 0;
            u64 offset          = 0;
            const char* name    = "";
            const char* color   = "";
        };

        template<typename T>
        void dump(const T& obj, const char* name, std::vector<FieldColor> fields) {

            const u8* bytes = (const u8*)&obj;
            u64 size = sizeof(T);

            println("{}========== {} | {} bytes =========={}", TERM_CYAN, name, size, TERM_RESET);

            for (u64 i = 0; i < size; ++i) {
                if (i % 4 == 0) print(" ");

                const char* color = TERM_GRAY;
                for (auto& f : fields) {
                    if (i >= f.offset && i < f.offset + f.size) {
                        color = f.color;
                        break;
                    }
                }

                print("{}{:08b}{}", color, bytes[i], TERM_RESET);
                if ((i + 1) % 16 == 0) println("");

            }
            if (size % 16 != 0) println("");

            println("\nLegend:");
            for (auto& f : fields) {
                println("{}@{} {} [{}..{}]", f.color, TERM_RESET, f.name, f.offset, f.offset + f.size - 1);
            }
            println("{}@{} Padding\n", TERM_GRAY, TERM_RESET);

        }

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