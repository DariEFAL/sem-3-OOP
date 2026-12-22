#include "Transport.hpp"
#include <cmath>
#include <istream>
#include <ostream>
#include <stdexcept>

Transport::Transport() : seats_(1), range_(1.0) {}

Transport::Transport(int seats, double range) : seats_(seats), range_(range) {
    if (seats <= 0) {
        throw std::invalid_argument("Seats must be positive");
    }
    if (range < 0.0) {
        throw std::invalid_argument("Range must be non-negative");
    }
}

Transport::operator double() const {
    return metric();
}

bool Transport::operator==(const Transport& other) const {
    constexpr double kEps = 1e-6;
    return std::abs(metric() - other.metric()) < kEps;
}

std::ostream& operator<<(std::ostream& os, const Transport& t) {
    t.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Transport& t) {
    t.read(is);
    return is;
}
