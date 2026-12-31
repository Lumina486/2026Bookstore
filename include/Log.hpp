#pragma once

struct Trade {
    long long in = 0, out = 0;
};

struct Trade_Record {
    char user_id[31]{};
    char isbn[31]{};
    long long quantity = 0;
    long long money = 0;
};