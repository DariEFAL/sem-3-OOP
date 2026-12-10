#pragma once
#include <cstddef>
#include <iosfwd>

class String final {
    char* data_;
    std::size_t size_;
    std::size_t capacity_;

public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    String();
    String(const char* s);
    String(const String& other);
    String(String&& other) noexcept;
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    ~String();

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    const char* c_str() const noexcept;

    void reserve(std::size_t new_capacity);
    void push_back(char c);
    void append(const String& other);
    void print(std::ostream& os) const;
    std::size_t find(const String& substr) const noexcept;
    String remove_char(char c) const;

    friend void swap(String& a, String& b) noexcept;
};
