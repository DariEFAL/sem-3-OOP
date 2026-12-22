#pragma once
#include "Transport.hpp"

class Car final : public Transport {
private:
    double fuel_;
    bool electric_;

public:
    Car();
    Car(int seats, double range, double fuel, bool electric);
    Car(const Car&) = default;
    Car(Car&&) noexcept = default;
    Car& operator=(const Car&) = delete;
    Car& operator=(Car&&) = delete;
    ~Car() override = default;

    double metric() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    bool isElectric() const;
};
