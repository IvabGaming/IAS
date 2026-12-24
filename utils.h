#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <stddef.h>
#include <filesystem>
#include <algorithm>

#if !defined(_WIN32)
#include <pwd.h>
#include <unistd.h>
#endif

inline std::ostream& operator""_p(const char* str, size_t len) {
    return std::cout.write(str, len);
}

inline std::ostream& operator""_pln(const char* str, size_t len) {
    return std::cout.write(str, len) << '\n';
}

inline std::ostream& operator""_e(const char* str, size_t len) {
    return std::cerr.write(str, len);
}

inline std::ostream& operator""_eln(const char* str, size_t len) {
    return std::cerr.write(str, len) << '\n';
}

namespace utils_ {
    constexpr uint64_t base62_to_u64(const char* str) {
        uint64_t result = 0;
    
        for (size_t i = 0; str[i] != '\0'; ++i) {
            char c = str[i];
            uint64_t val = 0;
    
            if (c >= '0' && c <= '9') {
                val = c - '0';          // 0–9
            } else if (c >= 'A' && c <= 'Z') {
                val = c - 'A' + 10;     // 10–35
            } else if (c >= 'a' && c <= 'z') {
                val = c - 'a' + 36;     // 36–61
            } else {
                return 0;               // Invalid character
            }
    
            result = result * 62 + val;
        }
    
        return result;
    }

    constexpr uint64_t base62_to_u64(char c) {
        uint64_t result = 0;
        uint64_t val = 0;
    
        if (c >= '0' && c <= '9') {
            val = c - '0';          // 0–9
        } else if (c >= 'A' && c <= 'Z') {
            val = c - 'A' + 10;     // 10–35
        } else if (c >= 'a' && c <= 'z') {
            val = c - 'a' + 36;     // 36–61
        } else {
            return 0;               // Invalid character
        }
    
        result = result * 62 + val;
    
        return result;
    }

    std::filesystem::path get_home_dir() {
        #if defined(_WIN32)
            if (const char* userprofile = std::getenv("USERPROFILE")) {
                return userprofile;
            }
            const char* homedrive = std::getenv("HOMEDRIVE");
            const char* homepath = std::getenv("HOMEPATH");
            if (homedrive && homepath) {
                return std::filesystem::path(homedrive) / homepath;
            }
        #else
            if (const char* home = std::getenv("HOME")) {
                return home;
            }
            if (struct passwd* pw = getpwuid(getuid())) {
                return pw->pw_dir;
            }
        #endif
        return {}; // Returns empty path if not found
    }

    std::string u64_to_base62(uint64_t value) {
        static constexpr char alphabet[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    
        if (value == 0) {
            return "0";
        }
    
        std::string out;
        out.reserve(11); // uint64_t max fits in 11 base-62 chars
    
        while (value > 0) {
            out.push_back(alphabet[value % 62]);
            value /= 62;
        }
    
        std::reverse(out.begin(), out.end());
        return out;
    }

    std::string trim(const std::string& str) {
        const std::string whitespace = " \t\n\r\f\v";
        
        const size_t start = str.find_first_not_of(whitespace);
        if (start == std::string::npos) {
            return ""; // String is all whitespace
        }
        
        const size_t end = str.find_last_not_of(whitespace);
        return str.substr(start, end - start + 1);
    }
}

#endif