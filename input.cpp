#include "header.hpp"
#include <algorithm>
#include <cctype>

std::string InputCleaner::toLower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return out;
}

std::string InputCleaner::trim(const std::string& s) {
    std::size_t i = 0, j = s.size();
    while (i < j && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    while (j > i && std::isspace(static_cast<unsigned char>(s[j - 1]))) --j;
    return s.substr(i, j - i);
}

std::string InputCleaner::normalize(const std::string& s) {
    std::string t = trim(s);
    std::string out;
    out.reserve(t.size());
    bool prev_space = false;
    for (unsigned char c : t) {
        if (std::isspace(c)) {
            if (!prev_space) { out.push_back(' '); prev_space = true; }
        } else {
            out.push_back(static_cast<char>(c));
            prev_space = false;
        }
    }
    return toLower(out);
}