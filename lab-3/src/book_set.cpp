#include "book_set.h"
#include <ostream>
#include <stdexcept>
#include <utility>

BookSet::BookSet() : data_(nullptr), size_(0), capacity_(0) {
}

BookSet::BookSet(const BookSet& other)
    : data_(other.size_ > 0 ? new Book[other.size_] : nullptr),
      size_(other.size_),
      capacity_(other.size_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

BookSet::BookSet(BookSet&& other) noexcept
    : data_(std::exchange(other.data_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {
}

BookSet& BookSet::operator=(const BookSet& other) {
    if (this != &other) {
        BookSet tmp(other);
        swap(tmp);
    }
    return *this;
}

BookSet& BookSet::operator=(BookSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = std::exchange(other.data_, nullptr);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

BookSet::~BookSet() {
    delete[] data_;
}

void BookSet::swap(BookSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

std::size_t BookSet::lower_bound(const Book& item) const noexcept {
    std::size_t left = 0;
    std::size_t right = size_;
    while (left < right) {
        std::size_t mid = left + (right - left) / 2;
        if (data_[mid] < item) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

void BookSet::grow() {
    std::size_t next_cap = capacity_ == 0 ? 1 : capacity_ * 2;
    Book* next = new Book[next_cap];
    for (std::size_t i = 0; i < size_; ++i) {
        next[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = next;
    capacity_ = next_cap;
}

bool BookSet::add(const Book& item) {
    std::size_t pos = lower_bound(item);
    if (pos < size_ && data_[pos] == item) {
        return false;
    }
    if (size_ == capacity_) {
        grow();
    }
    for (std::size_t i = size_; i > pos; --i) {
        data_[i] = std::move(data_[i - 1]);
    }
    data_[pos] = item;
    ++size_;
    return true;
}

bool BookSet::remove(const Book& item) {
    std::size_t pos = lower_bound(item);
    if (pos == size_ || !(data_[pos] == item)) {
        return false;
    }
    for (std::size_t i = pos; i + 1 < size_; ++i) {
        data_[i] = std::move(data_[i + 1]);
    }
    --size_;
    data_[size_] = Book();
    return true;
}

bool BookSet::contains(const Book& item) const {
    std::size_t pos = lower_bound(item);
    return pos < size_ && data_[pos] == item;
}

bool BookSet::operator()(const Book& item) const {
    return contains(item);
}

std::size_t BookSet::size() const noexcept {
    return size_;
}

bool BookSet::empty() const noexcept {
    return size_ == 0;
}

const Book& BookSet::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("index out of range");
    }
    return data_[index];
}

BookSet& BookSet::operator+=(const Book& item) {
    add(item);
    return *this;
}

BookSet& BookSet::operator-=(const Book& item) {
    remove(item);
    return *this;
}

BookSet BookSet::operator|(const BookSet& other) const {
    BookSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.add(data_[i++]);
        } else if (other.data_[j] < data_[i]) {
            result.add(other.data_[j++]);
        } else {
            result.add(data_[i]);
            ++i;
            ++j;
        }
    }
    while (i < size_) {
        result.add(data_[i++]);
    }
    while (j < other.size_) {
        result.add(other.data_[j++]);
    }
    return result;
}

BookSet BookSet::operator&(const BookSet& other) const {
    BookSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            ++i;
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            result.add(data_[i]);
            ++i;
            ++j;
        }
    }
    return result;
}

BookSet BookSet::operator-(const BookSet& other) const {
    BookSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.add(data_[i++]);
        } else if (other.data_[j] < data_[i]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }
    while (i < size_) {
        result.add(data_[i++]);
    }
    return result;
}

bool BookSet::operator==(const BookSet& other) const {
    if (size_ != other.size_) {
        return false;
    }
    for (std::size_t i = 0; i < size_; ++i) {
        if (!(data_[i] == other.data_[i])) {
            return false;
        }
    }
    return true;
}

bool BookSet::operator!=(const BookSet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const BookSet& set) {
    os << '{';
    for (std::size_t i = 0; i < set.size_; ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << set.data_[i];
    }
    return os << '}';
}
