#include <config.hpp>


namespace MK {
    
    bool IsAlpha(char _char) {
        return (('a' <= _char && _char <= 'z') || ('A' <= _char && _char <= 'Z') || (_char == '_'));
    }

    bool IsNum(char _char) {
        return ('0' <= _char && _char <= '9');
    }

    str CharMul(char _char, u32 count) {
        str result = "";
        for (u32 i = 0; i < count; i++) {
            result += _char;
        }
        return result;
    }

    str StringMul(str _str, u32 count) {
        str result = "";
        for (u32 i = 0; i < count; i++) {
            result += _str;
        }
        return result;
    }

    str readF(const str& path) {
        std::ifstream t(path);
        str result;
        
        t.seekg(0, std::ios::end);
        result.reserve(t.tellg());
        t.seekg(0, std::ios::beg);
        
        result.assign((std::istreambuf_iterator<char>(t)), std::istreambuf_iterator<char>());
        
        return result;
    }

    void writeF(const str& path, const str& data) {
        std::ofstream file(path);

        if (file.is_open()) {
            file << data;
        } else {
            std::cerr << "Failed to write to file: " << path << std::endl;
        }

        file.close();
    }


    std::vector<str> split(str input, std::initializer_list<char> split_chars) {
        std::vector<str> result;

        // the initial stuff
        u32 start = 0;

        // iterate through the entire string.
        for (u32 end = 0; end < input.size(); end++) {
            char current_character = input[end];

            // check if the current character is in split_chars thingy, if so update the end, add to the result, then update the start.
            for (char c: split_chars) {
                if (c == current_character) {
                    result.push_back(input.substr(start, end - start));
                    start = end + 1;
                }
            }
        }
        // Add the last part as well. This ensures that there'll always be at leas one thingy in the result
        result.push_back(input.substr(start));

        return result;
    }

    u64 hashVec3(ivec3 in) {
        u64 h0 = std::hash<i32>{}(in.x);
        u64 h1 = std::hash<i32>{}(in.y);
        u64 h2 = std::hash<i32>{}(in.z);

        // return combined hash
        return static_cast<u64>((h0 << 0) ^ (h1 << 1) ^ (h2 << 2));
    }
    u64 hashVec3(i32 _x, i32 _y, i32 _z) {
        u64 h0 = std::hash<i32>{}(_x);
        u64 h1 = std::hash<i32>{}(_y);
        u64 h2 = std::hash<i32>{}(_z);

        // return combined hash
        return static_cast<u64>((h0 << 0) ^ (h1 << 1) ^ (h2 << 2));
    }
}