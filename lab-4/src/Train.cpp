#include "Train.hpp"
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

Train::Train() : Transport(), energy_(1.0), speed_(100.0) {}

Train::Train(int seats, double range, double energy, double speed)
    : Transport(seats, range), energy_(energy), speed_(speed) {
    if (energy_ <= 0.0) {
        throw std::invalid_argument("Energy must be positive");
    }
    if (speed_ < 0.0) {
        throw std::invalid_argument("Speed must be non-negative");
    }
}

double Train::metric() const {
    return (static_cast<double>(seats_) * range_) / energy_;
}

void Train::print(std::ostream& os) const {
    os << "Train: seats " << seats_
       << " range " << range_
       << " energy " << energy_
       << " speed " << speed_;
}

void Train::read(std::istream& is) {
    std::string tag, k1, k2, k3, k4;
    int seats = 0;
    double range = 0.0;
    double energy = 0.0;
    double speed = 0.0;

    if (!(is >> tag >> k1 >> seats >> k2 >> range >> k3 >> energy >> k4 >> speed) ||
        tag != "Train:" || k1 != "seats" || k2 != "range" || k3 != "energy" || k4 != "speed") {
        is.setstate(std::ios::failbit);
        return;
    }

    Train temp(seats, range, energy, speed);
    seats_ = temp.seats_;
    range_ = temp.range_;
    energy_ = temp.energy_;
    speed_ = temp.speed_;
}

Transport* Train::clone() const {
    return new Train(*this);
}

bool Train::isHighSpeed() const {
    return speed_ > 200.0;
}
