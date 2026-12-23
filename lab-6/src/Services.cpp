#include "Services.hpp"
#include <algorithm>
#include <iomanip>
#include <numeric>
#include <ostream>
#include <stdexcept>
#include <utility>

TicketCommandService::TicketCommandService(AviationRepository& repo,
                                           const TicketFactory& factory) noexcept
    : repo_(repo), factory_(factory) {}

void TicketCommandService::create_ticket(const std::string& type_key,
                                         int id,
                                         int flight_id,
                                         std::string passenger) {
    auto ticket = factory_.create(type_key, id, flight_id, std::move(passenger));
    repo_.add_ticket(std::move(ticket));
}

void TicketCommandService::update_passenger(int ticket_id, std::string new_passenger) {
    Ticket* ticket = repo_.find_ticket(ticket_id);
    if (!ticket) {
        throw std::out_of_range("Билет для обновления не найден");
    }
    ticket->set_passenger_name(std::move(new_passenger));
}

void TicketCommandService::update_flight_base_price(int flight_id, double new_base_price) {
    if (new_base_price <= 0.0) {
        throw std::invalid_argument("Новая цена рейса должна быть > 0");
    }
    Flight& flight = repo_.get_flight_mut(flight_id);
    flight.base_price = new_base_price;
}

bool TicketCommandService::delete_ticket(int ticket_id) {
    return repo_.remove_ticket_by_id(ticket_id);
}

std::size_t TicketCommandService::delete_by_criterion(const ITicketCriterion& criterion) {
    auto& tickets = repo_.tickets_mut();
    const std::size_t before = tickets.size();

    auto new_end = std::remove_if(tickets.begin(), tickets.end(),
                                  [this, &criterion](const std::unique_ptr<Ticket>& t) {
                                      const Flight& flight = repo_.get_flight(t->flight_id());
                                      const Destination& dest = repo_.get_destination(flight.destination_id);
                                      return criterion.matches(*t, flight, dest);
                                  });
    tickets.erase(new_end, tickets.end());
    return before - tickets.size();
}

TicketQueryService::TicketQueryService(const AviationRepository& repo) noexcept
    : repo_(repo) {}

TicketView TicketQueryService::build_view(const Ticket& ticket) const {
    const Flight& flight = repo_.get_flight(ticket.flight_id());
    const Destination& dest = repo_.get_destination(flight.destination_id);
    return TicketView{
        ticket.id(),
        ticket.passenger_name(),
        ticket.class_name(),
        flight.flight_number,
        dest.city,
        ticket.calculate_price(flight.base_price),
        ticket.service_details()
    };
}

TicketView TicketQueryService::find_by_id(int ticket_id) const {
    const Ticket* ticket = repo_.find_ticket(ticket_id);
    if (!ticket) {
        throw std::out_of_range("Билет с таким ID не найден");
    }
    return build_view(*ticket);
}

std::vector<TicketView> TicketQueryService::get_all() const {
    std::vector<TicketView> result;
    result.reserve(repo_.tickets().size());
    for (const auto& t : repo_.tickets()) {
        result.push_back(build_view(*t));
    }
    return result;
}

std::vector<TicketView> TicketQueryService::select_by_criterion(const ITicketCriterion& criterion) const {
    std::vector<TicketView> result;
    for (const auto& t : repo_.tickets()) {
        const Flight& flight = repo_.get_flight(t->flight_id());
        const Destination& dest = repo_.get_destination(flight.destination_id);
        if (criterion.matches(*t, flight, dest)) {
            result.push_back(build_view(*t));
        }
    }
    return result;
}

std::size_t TicketQueryService::count_by_criterion(const ITicketCriterion& criterion) const {
    const auto& tickets = repo_.tickets();
    auto count = std::count_if(tickets.begin(), tickets.end(),
                               [this, &criterion](const std::unique_ptr<Ticket>& t) {
                                   const Flight& flight = repo_.get_flight(t->flight_id());
                                   const Destination& dest = repo_.get_destination(flight.destination_id);
                                   return criterion.matches(*t, flight, dest);
                               });
    return static_cast<std::size_t>(count);
}

double TicketQueryService::calculate_total_revenue() const {
    const auto& tickets = repo_.tickets();
    return std::accumulate(tickets.begin(), tickets.end(), 0.0,
                           [this](double sum, const std::unique_ptr<Ticket>& t) {
                               const Flight& flight = repo_.get_flight(t->flight_id());
                               return sum + t->calculate_price(flight.base_price);
                           });
}

double TicketQueryService::calculate_average_price() const {
    const auto& tickets = repo_.tickets();
    if (tickets.empty()) {
        return 0.0;
    }
    return calculate_total_revenue() / static_cast<double>(tickets.size());
}

std::vector<TicketView> TicketQueryService::get_top_n_expensive(std::size_t n) const {
    std::vector<TicketView> all = get_all();
    std::sort(all.begin(), all.end(),
              [](const TicketView& a, const TicketView& b) {
                  if (a.final_price != b.final_price) {
                      return a.final_price > b.final_price;
                  }
                  return a.ticket_id < b.ticket_id;
              });
    if (n < all.size()) {
        all.resize(n);
    }
    return all;
}

void print_views(std::ostream& os, const std::vector<TicketView>& views) {
    if (views.empty()) {
        os << "Записей не найдено.\n";
        return;
    }
    std::for_each(views.begin(), views.end(), [&os](const TicketView& v) {
        os << "Билет #" << v.ticket_id
           << " | Пассажир: " << v.passenger
           << " | Класс: " << v.ticket_class
           << " | Рейс: " << v.flight_number << " (" << v.city << ")"
           << " | Цена: " << std::fixed << std::setprecision(2) << v.final_price
           << " | Услуги: " << v.details << '\n';
    });
}
