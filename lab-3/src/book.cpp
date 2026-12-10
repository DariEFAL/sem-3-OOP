#include "book.h"
#include <cstring>
#include <ostream>
#include <utility>

namespace {
    char* copy_cstr(const char* s) {
        const char* src = s ? s : "";
        std::size_t len = std::strlen(src);
        char* buf = new char[len + 1];
        std::memcpy(buf, src, len + 1);
        return buf;
    }
}

Book::Book() : title_(copy_cstr("")), year_(0) {
}

Book::Book(const char* title, int year) : title_(copy_cstr(title)), year_(year) {
}

Book::Book(const Book& other) : title_(copy_cstr(other.title_)), year_(other.year_) {
}

Book::Book(Book&& other) noexcept
    : title_(std::exchange(other.title_, nullptr)),
      year_(std::exchange(other.year_, 0)) {
}

Book& Book::operator=(const Book& other) {
    if (this != &other) {
        Book tmp(other);
        swap(tmp);
    }
    return *this;
}

Book& Book::operator=(Book&& other) noexcept {
    if (this != &other) {
        delete[] title_;
        title_ = std::exchange(other.title_, nullptr);
        year_ = std::exchange(other.year_, 0);
    }
    return *this;
}

Book::~Book() {
    delete[] title_;
}

void Book::swap(Book& other) noexcept {
    std::swap(title_, other.title_);
    std::swap(year_, other.year_);
}

const char* Book::title() const noexcept {
    return title_ ? title_ : "";
}

int Book::year() const noexcept {
    return year_;
}

bool Book::operator==(const Book& other) const noexcept {
    return std::strcmp(title(), other.title()) == 0;
}

bool Book::operator<(const Book& other) const noexcept {
    return std::strcmp(title(), other.title()) < 0;
}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    return os << '(' << book.title() << ", " << book.year() << ')';
}
