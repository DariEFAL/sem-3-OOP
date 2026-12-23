#pragma once
#include <string>
#include "Entities.hpp"
#include "Ticket.hpp"

class ITicketCriterion {
public:
    virtual ~ITicketCriterion() = default;
    virtual std::string name() const = 0;
    virtual bool matches(const Ticket& ticket, const Flight& flight, const Destination& destination) const = 0;
};

class DestinationCriterion final : public ITicketCriterion {
public:
    explicit DestinationCriterion(std::string target_city);

    std::string name() const override;
    bool matches(const Ticket& ticket, const Flight& flight, const Destination& destination) const override;

private:
    std::string target_city_;
};

class MaxPriceCriterion final : public ITicketCriterion {
public:
    explicit MaxPriceCriterion(double max_price);

    std::string name() const override;
    bool matches(const Ticket& ticket, const Flight& flight, const Destination& destination) const override;

private:
    double max_price_;
};
