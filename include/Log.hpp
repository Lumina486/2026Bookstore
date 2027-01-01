#pragma once

#include <array>

struct Trade {
    long long in = 0, out = 0;
};

struct Log_Record {
    std::array<char, 31> user_id{};
    int privilege = 0;
    std::array<char, 16> action{};
    std::array<char, 31> target{};
    std::array<char, 301> detail{};
    long long quantity = 0;
    long long money = 0;
};