#pragma once
#include <cstddef>
#include <iosfwd>
#include <memory>
#include "Patient.hpp"

class Selection {
private:
    std::unique_ptr<std::weak_ptr<Patient>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    
    void reserve(std::size_t new_capacity);

public:
    Selection() noexcept = default;
    Selection(const Selection& other);
    Selection& operator=(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(Selection&& other) noexcept;
    ~Selection() = default;

    void push_back(std::weak_ptr<Patient> item);

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    const std::weak_ptr<Patient>& operator[](std::size_t index) const noexcept;
    const std::weak_ptr<Patient>& at(std::size_t index) const;
};

std::ostream& operator<<(std::ostream& os, const Selection& selection);
