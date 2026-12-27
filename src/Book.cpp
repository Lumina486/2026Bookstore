#include "Book.hpp"

Book::Book(const std::string& _isbn) {
    std::memset(isbn, 0, sizeof isbn);
    std::memcpy(isbn, _isbn.data(), _isbn.size());
}

void Book::set_isbn(const std::string& _isbn) {
    std::memset(isbn, 0, sizeof isbn);
    std::memcpy(isbn, _isbn.data(), _isbn.size());
}

void Book::set_name(const std::string& _name) {
    std::memset(name, 0, sizeof name);
    std::memcpy(name, _name.data(), _name.size());
}

void Book::set_author(const std::string& _author) {
    std::memset(author, 0, sizeof author);
    std::memcpy(author, _author.data(), _author.size());
}

void Book::set_keyword(const std::string& _keyword) {
    std::memset(keyword, 0, sizeof keyword);
    std::memcpy(keyword, _keyword.data(), _keyword.size());
}

void Book::print() const {
    std::cout << isbn << '\t'
              << name << '\t'
              << author << '\t'
              << keyword << '\t'
              << price / 100 << '.' << std::setw(2) << std::setfill('0') << price % 100 << '\t'
              << quantity << std::endl;
}