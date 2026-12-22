#pragma once
#include "Transport.hpp"
#include <cstddef>

class TransportCollection {
private:
    Transport** items_;
    std::size_t size_;
    std::size_t capacity_;

    void resize(std::size_t new_capacity);
    void clear();

public:
    TransportCollection();
    TransportCollection(const TransportCollection& other);
    TransportCollection& operator=(const TransportCollection& other);
    TransportCollection(TransportCollection&& other) noexcept;
    TransportCollection& operator=(TransportCollection&& other) noexcept;
    ~TransportCollection();

    void add(Transport* item);
    void removeAt(std::size_t index);

    std::size_t size() const;
    bool empty() const;

    Transport* operator[](std::size_t index);
    const Transport* operator[](std::size_t index) const;

    double totalMetric() const;
    Transport* findMaxMetric();
    const Transport* findMaxMetric() const;
};