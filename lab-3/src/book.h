#pragma once
#include <iosfwd>

class Book final {
    char* title_;
    int year_;

public:
    Book();
    explicit Book(const char* title, int year);
    Book(const Book& other);
    Book(Book&& other) noexcept;
    Book& operator=(const Book& other);
    Book& operator=(Book&& other) noexcept;
    ~Book();

    const char* title() const noexcept;
    int year() const noexcept;

    void swap(Book& other) noexcept;

    bool operator==(const Book& other) const noexcept;
    bool operator<(const Book& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Book& book);
};
