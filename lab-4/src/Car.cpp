#include "Car.hpp"
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

Car::Car() : Transport(), fuel_(1.0), electric_(false) {}

Car::Car(int seats, double range, double fuel, bool electric)
    : Transport(seats, range), fuel_(fuel), electric_(electric) {
    if (fuel_ <= 0.0) {
        throw std::invalid_argument("Fuel must be positive");
    }
}

double Car::metric() const {
    return (static_cast<double>(seats_) * range_) / fuel_;
}

void Car::print(std::ostream& os) const {
    os << "Car: seats " << seats_
       << " range " << range_
       << " fuel " << fuel_
       << " electric " << (electric_ ? 1 : 0);
}

void Car::read(std::istream& is) {
    std::string tag, k1, k2, k3, k4;
    int seats = 0;
    double range = 0.0;
    double fuel = 0.0;
    int electric = 0;

    if (!(is >> tag >> k1 >> seats >> k2 >> range >> k3 >> fuel >> k4 >> electric) ||
        tag != "Car:" || k1 != "seats" || k2 != "range" || k3 != "fuel" || k4 != "electric") {
        is.setstate(std::ios::failbit);
        return;
    }

    if (electric != 0 && electric != 1) {
        throw std::invalid_argument("Electric flag must be 0 or 1");
    }

    Car temp(seats, range, fuel, electric == 1);
    seats_ = temp.seats_;
    range_ = temp.range_;
    fuel_ = temp.fuel_;
    electric_ = temp.electric_;
}

Transport* Car::clone() const {
    return new Car(*this);
}

bool Car::isElectric() const {
    return electric_;
}
