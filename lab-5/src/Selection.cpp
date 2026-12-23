#include "Selection.hpp"
#include <ostream>
#include <stdexcept>
#include <utility>

Selection::Selection(const Selection& other)
    : data_(other.size_ > 0 ? std::make_unique<std::weak_ptr<Patient>[]>(other.size_) : nullptr),
      size_(other.size_),
      capacity_(other.size_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection tmp(other);
        *this = std::move(tmp);
    }
    return *this;
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

void Selection::push_back(std::weak_ptr<Patient> item) {
    if (size_ == capacity_) {
        std::size_t new_capacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        reserve(new_capacity);
    }
    data_[size_++] = std::move(item);
}

std::size_t Selection::size() const noexcept {
    return size_;
}

std::size_t Selection::capacity() const noexcept {
    return capacity_;
}

bool Selection::empty() const noexcept {
    return size_ == 0;
}

const std::weak_ptr<Patient>& Selection::operator[](std::size_t index) const noexcept {
    return data_[index];
}

const std::weak_ptr<Patient>& Selection::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Индекс выходит за границы выборки");
    }
    return data_[index];
}

void Selection::reserve(std::size_t new_capacity) {
    auto new_data = std::make_unique<std::weak_ptr<Patient>[]>(new_capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = std::move(data_[i]);
    }
    data_ = std::move(new_data);
    capacity_ = new_capacity;
}

std::ostream& operator<<(std::ostream& os, const Selection& selection) {
    os << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto patient = selection[i].lock()) {
            os << *patient << '\n';
        } else {
            os << "<expired>\n";
        }
    }
    return os;
}
