#include "Plane.hpp"
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

Plane::Plane() : Transport(), fuel_(1.0), jet_(true) {}

Plane::Plane(int seats, double range, double fuel, bool jet)
    : Transport(seats, range), fuel_(fuel), jet_(jet) {
    if (fuel_ <= 0.0) {
        throw std::invalid_argument("Fuel must be positive");
    }
}

double Plane::metric() const {
    return (static_cast<double>(seats_) * range_) / fuel_;
}

void Plane::print(std::ostream& os) const {
    os << "Plane: seats " << seats_
       << " range " << range_
       << " fuel " << fuel_
       << " jet " << (jet_ ? 1 : 0);
}

void Plane::read(std::istream& is) {
    std::string tag, k1, k2, k3, k4;
    int seats = 0;
    double range = 0.0;
    double fuel = 0.0;
    int jet = 0;

    if (!(is >> tag >> k1 >> seats >> k2 >> range >> k3 >> fuel >> k4 >> jet) ||
        tag != "Plane:" || k1 != "seats" || k2 != "range" || k3 != "fuel" || k4 != "jet") {
        is.setstate(std::ios::failbit);
        return;
    }

    if (jet != 0 && jet != 1) {
        throw std::invalid_argument("Jet flag must be 0 or 1");
    }

    Plane temp(seats, range, fuel, jet == 1);
    seats_ = temp.seats_;
    range_ = temp.range_;
    fuel_ = temp.fuel_;
    jet_ = temp.jet_;
}

Transport* Plane::clone() const {
    return new Plane(*this);
}

bool Plane::isJet() const {
    return jet_;
}
