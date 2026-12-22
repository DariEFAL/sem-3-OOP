#pragma once
#include <iosfwd>

class Transport {
protected:
    int seats_;
    double range_;

    Transport();
    Transport(int seats, double range);
    Transport(const Transport&) = default;
    Transport(Transport&&) noexcept = default;
    Transport& operator=(const Transport&) = delete;
    Transport& operator=(Transport&&) = delete;

public:
    virtual ~Transport() = default;

    virtual double metric() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual Transport* clone() const = 0;

    explicit operator double() const;
    bool operator==(const Transport& other) const;
};

std::ostream& operator<<(std::ostream& os, const Transport& t);
std::istream& operator>>(std::istream& is, Transport& t);
