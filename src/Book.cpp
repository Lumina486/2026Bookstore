#include "Book.hpp"

Book::Book(const std::string& _isbn) : isbn(str2arr<21>(_isbn)) {}

void Book::print() const {
    std::cout << isbn.data() << '\t'
              << name.data() << '\t'
              << author.data() << '\t'
              << keyword.data() << '\t'
              << price / 100 << '.' << std::setw(2) << std::setfill('0') << price % 100 << '\t'
              << quantity << std::endl;
}