#pragma once

#include <array>

struct Trade {
    long long in = 0, out = 0;
};

struct Trade_Record {
    std::array<char, 31> user_id{};
    std::array<char, 21> isbn{};
    long long quantity = 0;
    long long money = 0;
};