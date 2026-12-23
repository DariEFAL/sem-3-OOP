#include "Repository.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

void AviationRepository::add_destination(Destination dest) {
    if (destinations_.count(dest.id) > 0) {
        throw std::invalid_argument("Направление с таким ID уже существует");
    }
    destinations_.emplace(dest.id, std::move(dest));
}

const Destination& AviationRepository::get_destination(int id) const {
    auto it = destinations_.find(id);
    if (it == destinations_.end()) {
        throw std::out_of_range("Направление не найдено");
    }
    return it->second;
}

const std::map<int, Destination>& AviationRepository::destinations() const noexcept {
    return destinations_;
}

void AviationRepository::add_flight(Flight flight) {
    if (flights_.count(flight.id) > 0) {
        throw std::invalid_argument("Рейс с таким ID уже существует");
    }
    if (destinations_.count(flight.destination_id) == 0) {
        throw std::invalid_argument("Указано несуществующее направление для рейса");
    }
    flights_.emplace(flight.id, std::move(flight));
}

const Flight& AviationRepository::get_flight(int id) const {
    auto it = flights_.find(id);
    if (it == flights_.end()) {
        throw std::out_of_range("Рейс не найден");
    }
    return it->second;
}

Flight& AviationRepository::get_flight_mut(int id) {
    auto it = flights_.find(id);
    if (it == flights_.end()) {
        throw std::out_of_range("Рейс не найден");
    }
    return it->second;
}

const std::map<int, Flight>& AviationRepository::flights() const noexcept {
    return flights_;
}

void AviationRepository::add_ticket(std::unique_ptr<Ticket> ticket) {
    if (!ticket) {
        throw std::invalid_argument("Пустой указатель на билет");
    }
    if (find_ticket(ticket->id()) != nullptr) {
        throw std::invalid_argument("Билет с таким ID уже существует");
    }
    if (flights_.count(ticket->flight_id()) == 0) {
        throw std::invalid_argument("Указан несуществующий рейс для билета");
    }
    tickets_.push_back(std::move(ticket));
}

Ticket* AviationRepository::find_ticket(int id) const noexcept {
    auto it = std::find_if(tickets_.begin(), tickets_.end(),
                           [id](const std::unique_ptr<Ticket>& t) { return t->id() == id; });
    return (it != tickets_.end()) ? it->get() : nullptr;
}

bool AviationRepository::remove_ticket_by_id(int id) {
    auto it = std::remove_if(tickets_.begin(), tickets_.end(),
                             [id](const std::unique_ptr<Ticket>& t) { return t->id() == id; });
    if (it == tickets_.end()) {
        return false;
    }
    tickets_.erase(it, tickets_.end());
    return true;
}

std::vector<std::unique_ptr<Ticket>>& AviationRepository::tickets_mut() noexcept {
    return tickets_;
}

const std::vector<std::unique_ptr<Ticket>>& AviationRepository::tickets() const noexcept {
    return tickets_;
}
