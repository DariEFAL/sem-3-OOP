#pragma once
#include "book.h"
#include <cstddef>
#include <iosfwd>

class BookSet final {
    Book* data_;
    std::size_t size_;
    std::size_t capacity_;

    std::size_t lower_bound(const Book& item) const noexcept;
    void grow();

public:
    BookSet();
    BookSet(const BookSet& other);
    BookSet(BookSet&& other) noexcept;
    BookSet& operator=(const BookSet& other);
    BookSet& operator=(BookSet&& other) noexcept;
    ~BookSet();

    void swap(BookSet& other) noexcept;

    bool add(const Book& item);
    bool remove(const Book& item);
    bool contains(const Book& item) const;
    bool operator()(const Book& item) const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    const Book& operator[](std::size_t index) const;

    BookSet& operator+=(const Book& item);
    BookSet& operator-=(const Book& item);

    BookSet operator|(const BookSet& other) const;
    BookSet operator&(const BookSet& other) const;
    BookSet operator-(const BookSet& other) const;

    bool operator==(const BookSet& other) const;
    bool operator!=(const BookSet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const BookSet& set);
};
