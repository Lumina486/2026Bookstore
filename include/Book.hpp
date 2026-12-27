#pragma once

#include <set>
#include <string>
#include <cstring>
#include <iostream>
#include <iomanip>

class Book {
public:
    char isbn[21]{};
    char name[61]{};
    char author[61]{};
    char keyword[61]{};
    long long price = 0;
    long long quantity = 0;

    Book() = default;

    Book(const std::string& _isbn);
    void set_isbn(const std::string& _isbn);
    void set_name(const std::string& _name);
    void set_author(const std::string& _isbn);
    void set_keyword(const std::string& _keyword);
    void print() const;
};