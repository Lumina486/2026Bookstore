#pragma once

#include <string>
#include <cstring>

class Book {
public:
    char isbn[21];
    char name[61];
    char author[61];
    char keyword[61];
    double price = 0;
    int quantity = 0;

    Book() = default;

    Book(const std::string& _isbn) {
        std::memcpy(isbn, _isbn.data(), _isbn.size());
    }
};