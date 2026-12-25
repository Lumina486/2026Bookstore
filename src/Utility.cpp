#include "Utility.hpp"

bool charset1_check(const std::string& str) {
    for (char c : str)
        if (!isalnum(c) && c != '_') return false;
    return true;
}

bool charset2_check(const std::string& str) {
    for (char c : str)
        if (c < 0x20 || c > 0x7E || c == '"') return false;
    return true;
}

bool charset3_check(const std::string& str) {
    for (char c : str)
        if (c < 0x20 || c > 0x7E) return false;
    return true;
}

bool isbn_check(const std::string& isbn) {
    if (!isbn.empty() && isbn.size() > 20) return false;
    for (char c : isbn)
        if (c < 0x20 || c > 0x7E) return false;
    return true;
}

bool price_get(const std::string& str, double& price) {
    if (str.empty() || str.size() > 13 || str.find_first_not_of("0123456789.") != std::string::npos) return false;
    auto pos = str.find('.');
    if (pos != std::string::npos) {
        auto len = str.size() - pos - 1;
        if (pos == 0 || len == 0 || len > 2 || str.find('.', pos + 1) != std::string::npos)
            return false;
    }
    price = std::stod(str);
    return true;
}

bool split_keywords(const std::string& str, std::set<std::string>& keyset) {
    keyset.clear();
    for (int i = 0; ; ) {
        int nxt = str.find('|', i);
        auto key = str.substr(i, nxt - i);
        if (key.empty() || keyset.count(key)) return false;
        keyset.insert(key);
        if (nxt == std::string::npos) return true;
        i = nxt + 1;
    }
}

template<std::size_t N>
std::array<char, N> str2arr(const std::string& str) {
    std::array<char, N> arr; std::copy(str.begin(), str.end(), arr.begin());
    return arr;
}