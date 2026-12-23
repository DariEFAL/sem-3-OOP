#pragma once
#include <map>
#include <memory>
#include <vector>
#include "Entities.hpp"
#include "Ticket.hpp"

class AviationRepository {
public:
    void add_destination(Destination dest);
    const Destination& get_destination(int id) const;
    const std::map<int, Destination>& destinations() const noexcept;

    void add_flight(Flight flight);
    const Flight& get_flight(int id) const;
    Flight& get_flight_mut(int id);
    const std::map<int, Flight>& flights() const noexcept;

    void add_ticket(std::unique_ptr<Ticket> ticket);
    Ticket* find_ticket(int id) const noexcept;
    bool remove_ticket_by_id(int id);
    std::vector<std::unique_ptr<Ticket>>& tickets_mut() noexcept;
    const std::vector<std::unique_ptr<Ticket>>& tickets() const noexcept;

private:
    std::map<int, Destination> destinations_;
    std::map<int, Flight> flights_;
    std::vector<std::unique_ptr<Ticket>> tickets_;
};
