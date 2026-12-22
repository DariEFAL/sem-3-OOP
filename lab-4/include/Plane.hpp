#pragma once
#include "Transport.hpp"

class Plane final : public Transport {
private:
    double fuel_;
    bool jet_;

public:
    Plane();
    Plane(int seats, double range, double fuel, bool jet);
    Plane(const Plane&) = default;
    Plane(Plane&&) noexcept = default;
    Plane& operator=(const Plane&) = delete;
    Plane& operator=(Plane&&) = delete;
    ~Plane() override = default;

    double metric() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    bool isJet() const;
};
