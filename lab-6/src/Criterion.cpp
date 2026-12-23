#include "Criterion.hpp"
#include <sstream>
#include <stdexcept>
#include <utility>

DestinationCriterion::DestinationCriterion(std::string target_city) : target_city_(std::move(target_city)) {
    if (target_city_.empty()) {
        throw std::invalid_argument("Город для поиска не может быть пустым");
    }
}

std::string DestinationCriterion::name() const {
    return "По направлению (" + target_city_ + ")";
}

bool DestinationCriterion::matches(const Ticket&,
                                   const Flight&,
                                   const Destination& destination) const {
    return destination.city == target_city_;
}

MaxPriceCriterion::MaxPriceCriterion(double max_price) : max_price_(max_price) {
    if (max_price_ <= 0.0) {
        throw std::invalid_argument("Максимальная цена должна быть > 0");
    }
}

std::string MaxPriceCriterion::name() const {
    std::ostringstream oss;
    oss << "По цене <= " << max_price_;
    return oss.str();
}

bool MaxPriceCriterion::matches(const Ticket& ticket,
                                const Flight& flight,
                                const Destination&) const {
    return ticket.calculate_price(flight.base_price) <= max_price_;
}