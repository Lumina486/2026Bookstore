#pragma once

#include <string>
#include <set>

bool charset1_check(const std::string& str);
bool charset2_check(const std::string& str);
bool charset3_check(const std::string& str);
bool isbn_check(const std::string& isbn);
bool price_get(const std::string& str, double& price);
bool split_keywords(const std::string& str, std::set<std::string>& keyset);

template<std::size_t N>
std::array<char, N> str2arr(const std::string& str);