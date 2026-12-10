#include "myString.h"
#include <cstring>
#include <utility>
#include <ostream>

String::String() : data_(new char[2]), size_(0), capacity_(1) {
    data_[0] = '\0';
}

String::String(const char* s) : data_(nullptr), size_(s ? std::strlen(s) : 0), capacity_(size_ > 0 ? size_ : 1) {
    data_ = new char[capacity_ + 1];
    if (size_ > 0) {
        std::memcpy(data_, s, size_);
    }
    data_[size_] = '\0';
}

String::String(const String& other) 
    : data_(nullptr), 
      size_(other.size_), 
      capacity_(other.capacity_ > 0 ? other.capacity_ : 1) {
    data_ = new char[capacity_ + 1];
    if (size_ > 0 && other.data_) {
        std::memcpy(data_, other.data_, size_);
    }
    data_[size_] = '\0';
}

String::String(String&& other) noexcept 
    : data_(std::exchange(other.data_, nullptr)), 
      size_(std::exchange(other.size_, 0)), 
      capacity_(std::exchange(other.capacity_, 0)) {

}

String& String::operator=(const String& other) {
    if (this != &other) {
        String temp(other);
        swap(*this, temp);
    }
    return *this;
}

String& String::operator=(String&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = std::exchange(other.data_, nullptr);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

String::~String() {
    delete[] data_;
}

void swap(String& a, String& b) noexcept {
    std::swap(a.data_, b.data_);
    std::swap(a.size_, b.size_);
    std::swap(a.capacity_, b.capacity_);
}

void String::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    char* next = new char[new_capacity + 1];
    if (size_ > 0 && data_) {
        std::memcpy(next, data_, size_);
    }
    next[size_] = '\0';
    delete[] data_;
    data_ = next;
    capacity_ = new_capacity;
}

void String::push_back(char c) {
    if (size_ == capacity_) {
        reserve(capacity_ > 0 ? capacity_ * 2 : 1);
    }
    data_[size_] = c;
    ++size_;
    data_[size_] = '\0';
}

void String::append(const String& other) {
    if (other.size_ == 0 || !other.data_) {
        return;
    }
    if (this == &other) {
        String copy(other);
        append(copy);
        return;
    }
    if (size_ + other.size_ > capacity_) {
        std::size_t next_cap = capacity_ > 0 ? capacity_ : 1;
        while (next_cap < size_ + other.size_) {
            next_cap *= 2;
        }
        reserve(next_cap);
    }
    std::memcpy(data_ + size_, other.data_, other.size_);
    size_ += other.size_;
    data_[size_] = '\0';
}

String String::remove_char(char c) const {
    String result;
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] != c) {
            result.push_back(data_[i]);
        }
    }
    return result;
}

std::size_t String::size() const noexcept {
    return size_;
}

std::size_t String::capacity() const noexcept {
    return capacity_;
}

bool String::empty() const noexcept {
    return size_ == 0;
}

const char* String::c_str() const noexcept {
    return data_ ? data_ : "";
}

void String::print(std::ostream& os) const {
    if (data_) {
        os << data_;
    }
}

std::size_t String::find(const String& substr) const noexcept {
    if (substr.size_ == 0) {
        return 0;
    }
    if (substr.size_ > size_ || !data_ || !substr.data_) {
        return npos;
    }
    for (std::size_t i = 0; i <= size_ - substr.size_; ++i) {
        if (std::memcmp(data_ + i, substr.data_, substr.size_) == 0) {
            return i;
        }
    }
    return npos;
}