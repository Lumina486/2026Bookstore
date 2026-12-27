#pragma once

#include <string>
#include <set>
#include <array>
#include <algorithm>

bool charset1_check(const std::string& str); // [UserID], [Password], [CurrentPassword], [NewPassword]
bool charset2_check(const std::string& str); // [BookName], [Author], [Keyword]
bool charset3_check(const std::string& str); // [Username]
bool isbn_check(const std::string& isbn);
bool quantity_get(const std::string& str, long long& quantity);
bool price_get(const std::string& str, long long& price);
bool split_keywords(const std::string& str, std::set<std::string>& keyset);

template<std::size_t N>
std::array<char, N> str2arr(const std::string& str);