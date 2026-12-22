#include "TransportCollection.hpp"
#include <stdexcept>
#include <utility>

TransportCollection::TransportCollection() : items_(nullptr), size_(0), capacity_(0) {}

TransportCollection::TransportCollection(const TransportCollection& other) : items_(nullptr), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        items_ = new Transport*[other.capacity_];
        capacity_ = other.capacity_;
        try {
            for (std::size_t i = 0; i < other.size_; ++i) {
                items_[i] = other.items_[i]->clone();
                ++size_;
            }
        } catch (...) {
            clear();
            throw;
        }
    }
}

TransportCollection& TransportCollection::operator=(const TransportCollection& other) {
    if (this != &other) {
        TransportCollection temp(other);
        std::swap(items_, temp.items_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }
    return *this;
}

TransportCollection::TransportCollection(TransportCollection&& other) noexcept 
    : items_(other.items_), size_(other.size_), capacity_(other.capacity_) {
    other.items_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

TransportCollection& TransportCollection::operator=(TransportCollection&& other) noexcept {
    if (this != &other) {
        clear();
        items_ = other.items_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.items_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

TransportCollection::~TransportCollection() {
    clear();
}

void TransportCollection::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete items_[i];
    }
    delete[] items_;
    items_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void TransportCollection::resize(std::size_t new_capacity) {
    Transport** new_items = new Transport*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_items[i] = items_[i];
    }
    delete[] items_;
    items_ = new_items;
    capacity_ = new_capacity;
}

void TransportCollection::add(Transport* item) {
    if (item == nullptr) {
        throw std::invalid_argument("Cannot add nullptr to collection");
    }
    if (size_ == capacity_) {
        std::size_t new_capacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        try {
            resize(new_capacity);
        } catch (...) {
            delete item;
            throw;
        }
    }
    items_[size_++] = item;
}

void TransportCollection::removeAt(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    delete items_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        items_[i] = items_[i + 1];
    }
    --size_;
}

std::size_t TransportCollection::size() const {
    return size_;
}

bool TransportCollection::empty() const {
    return size_ == 0;
}

Transport* TransportCollection::operator[](std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return items_[index];
}

const Transport* TransportCollection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return items_[index];
}

double TransportCollection::totalMetric() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        sum += items_[i]->metric();
    }
    return sum;
}

Transport* TransportCollection::findMaxMetric() {
    if (size_ == 0) {
        return nullptr;
    }
    Transport* max_item = items_[0];
    double max_val = max_item->metric();
    for (std::size_t i = 1; i < size_; ++i) {
        double current_val = items_[i]->metric();
        if (current_val > max_val) {
            max_val = current_val;
            max_item = items_[i];
        }
    }
    return max_item;
}

const Transport* TransportCollection::findMaxMetric() const {
    if (size_ == 0) {
        return nullptr;
    }
    const Transport* max_item = items_[0];
    double max_val = max_item->metric();
    for (std::size_t i = 1; i < size_; ++i) {
        double current_val = items_[i]->metric();
        if (current_val > max_val) {
            max_val = current_val;
            max_item = items_[i];
        }
    }
    return max_item;
}