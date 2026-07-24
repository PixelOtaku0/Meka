#include <utils.hpp>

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

    str formatBytes(u64 bytes) {
        constexpr std::array units { "B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB" };
        f64 size = static_cast<f64>(bytes);

        u64 i = std::min(static_cast<u64>(std::floor(std::log2(size) / 10)), 6ULL);     // min( floor( log(size, 1024)), 6 )
        f64 b = size / std::pow(2.0, i * 10);                                           // size / pow(1024, i)

        return (i == 0) ? std::format("{}{}", b, units[i]) : std::format("{:.2f}{}", b, units[i]);
    }

    str readF(path p) {
        ASSERT(std::filesystem::exists(p), "The given filepath does not exist");

        std::ifstream t(p);
        str result;

        t.seekg(0, std::ios::end);
        result.reserve(t.tellg());
        t.seekg(0, std::ios::beg);

        result.assign((std::istreambuf_iterator<char>(t)), std::istreambuf_iterator<char>());

        return result;
    }

    void writeF(path p, const str& data) {
        
        std::ofstream f(p);

        ASSERT(f.is_open(), "Failed to write to file '" + p.string() + "'");
        
        f << data;
        f.close();
    }


    std::vector<str> split(str input, std::initializer_list<char> split_chars) {
        std::vector<str> result;

        // the initial stuff
        u32 start = 0;

        // iterate through the entire string.
        for (u32 end = 0; end < input.size(); end++) {
            char current_character = input[end];

            // check if the current character is in split_chars thingy, if so update the end, add to the result, then update the start.
            for (char c : split_chars) {
                if (c == current_character) {
                    str split_str = input.substr(start, end - start);
                    if (!split_str.empty()) result.push_back(split_str);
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


    mat4 ComposeMat4(const vec3& t, const vec3& r, const vec3& s) {

        // translate
        mat4 T = glm::translate(mat4(1), t);

        // rotate
        mat4 R = glm::rotate(mat4(1), r.x, vec3(1, 0, 0)) *
            glm::rotate(mat4(1), r.y, vec3(0, 1, 0)) *
            glm::rotate(mat4(1), r.z, vec3(0, 0, 1));

        // scale
        mat4 S = glm::scale(mat4(1), s);

        // return product
        return T * R * S;
    }

    void DecomposeMat4(vec3& t, vec3& r, vec3& s, mat4& m) {

        // directly extract translation.
        t = vec3(m[3]);

        // get the 3x3 basis vectors.
        vec3 c0 = vec3(m[0]);
        vec3 c1 = vec3(m[1]);
        vec3 c2 = vec3(m[2]);

        // calculate scale.
        s.x = glm::length(c0);
        s.y = glm::length(c1);
        s.z = glm::length(c2);

        // avoid divide-by-zero errors.
        vec3 safe_s = vec3(
            (s.x == 0.0f) ? 0.001f : s.x,
            (s.x == 0.0f) ? 0.001f : s.y,
            (s.y == 0.0f) ? 0.001f : s.z
        );

        // remove scale from basis vectors.
        c0 /= safe_s.x;
        c1 /= safe_s.y;
        c2 /= safe_s.z;

        // create pure rotation matrix.
        mat3 R(c0, c1, c2);

        // extract euler angles while trying to avoid gimble lock. This was taken from ImGuizmos example, it took a while to find this.
        r.x = atan2f(R[1][2], R[2][2]);
        r.y = atan2f(-R[0][2], sqrtf(R[1][2] * R[1][2] + R[2][2] * R[2][2]));
        r.z = atan2f(R[0][1], R[0][0]);
    }

} // MK