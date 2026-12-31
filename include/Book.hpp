#pragma once

#include <set>
#include <string>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <array>
#include "Utility.hpp"

class Book {
public:
    std::array<char, 21> isbn{};
    std::array<char, 61> name{};
    std::array<char, 61> author{};
    std::array<char, 61> keyword{};
    long long price = 0;
    long long quantity = 0;

    Book() = default;

    Book(const std::string& _isbn);
    void print() const;
};