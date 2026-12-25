#include "Book.hpp"

Book::Book(const std::string& _isbn) {
    std::memcpy(isbn, _isbn.data(), _isbn.size());
}

void Book::set_isbn(const std::string& _isbn) {
    std::memcpy(isbn, _isbn.data(), _isbn.size());
}

void Book::set_author(const std::string& _author) {
    std::memcpy(author, _author.data(), _author.size());
}