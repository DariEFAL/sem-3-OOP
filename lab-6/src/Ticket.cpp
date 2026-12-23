#include "Ticket.hpp"
#include <stdexcept>
#include <utility>

Ticket::Ticket(int id, int flight_id, std::string passenger_name)
    : id_(id), flight_id_(flight_id), passenger_name_(std::move(passenger_name)) {
    if (id_ <= 0 || flight_id_ <= 0) {
        throw std::invalid_argument("ID билета и рейса должны быть > 0");
    }
    if (passenger_name_.empty()) {
        throw std::invalid_argument("Имя пассажира не может быть пустым");
    }
}

int Ticket::id() const noexcept {
    return id_;
}

int Ticket::flight_id() const noexcept {
    return flight_id_;
}

const std::string& Ticket::passenger_name() const noexcept {
    return passenger_name_;
}

void Ticket::set_passenger_name(std::string new_name) {
    if (new_name.empty()) {
        throw std::invalid_argument("Новое имя пассажира не может быть пустым");
    }
    passenger_name_ = std::move(new_name);
}

EconomyTicket::EconomyTicket(int id, int flight_id, std::string passenger_name)
    : Ticket(id, flight_id, std::move(passenger_name)) {}

std::string EconomyTicket::class_name() const {
    return "Эконом";
}

double EconomyTicket::calculate_price(double base_price) const {
    return base_price;
}

std::string EconomyTicket::service_details() const {
    return "Ручная кладь 10 кг, стандартное место";
}

BusinessTicket::BusinessTicket(int id, int flight_id, std::string passenger_name)
    : Ticket(id, flight_id, std::move(passenger_name)) {}

std::string BusinessTicket::class_name() const {
    return "Бизнес";
}

double BusinessTicket::calculate_price(double base_price) const {
    return base_price * 1.8;
}

std::string BusinessTicket::service_details() const {
    return "Багаж 32 кг, бизнес-зал, питание на борту";
}
