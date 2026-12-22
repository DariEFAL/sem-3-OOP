#pragma once
#include "Transport.hpp"

class Train final : public Transport {
private:
    double energy_;
    double speed_;

public:
    Train();
    Train(int seats, double range, double energy, double speed);
    Train(const Train&) = default;
    Train(Train&&) noexcept = default;
    Train& operator=(const Train&) = delete;
    Train& operator=(Train&&) = delete;
    ~Train() override = default;

    double metric() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    bool isHighSpeed() const;
};
