#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>
#include "Criterion.hpp"
#include "Repository.hpp"
#include "TicketFactory.hpp"

struct TicketView {
    int ticket_id;
    std::string passenger;
    std::string ticket_class;
    std::string flight_number;
    std::string city;
    double final_price;
    std::string details;
};

class TicketCommandService {
public:
    explicit TicketCommandService(AviationRepository& repo, const TicketFactory& factory) noexcept;

    void create_ticket(const std::string& type_key,
                       int id,
                       int flight_id,
                       std::string passenger);
    void update_passenger(int ticket_id, std::string new_passenger);
    void update_flight_base_price(int flight_id, double new_base_price);
    bool delete_ticket(int ticket_id);
    std::size_t delete_by_criterion(const ITicketCriterion& criterion);

private:
    AviationRepository& repo_;
    const TicketFactory& factory_;
};

class TicketQueryService {
public:
    explicit TicketQueryService(const AviationRepository& repo) noexcept;

    TicketView find_by_id(int ticket_id) const;
    std::vector<TicketView> get_all() const;
    std::vector<TicketView> select_by_criterion(const ITicketCriterion& criterion) const;
    std::size_t count_by_criterion(const ITicketCriterion& criterion) const;
    double calculate_total_revenue() const;
    double calculate_average_price() const;
    std::vector<TicketView> get_top_n_expensive(std::size_t n) const;

private:
    TicketView build_view(const Ticket& ticket) const;

    const AviationRepository& repo_;
};

void print_views(std::ostream& os, const std::vector<TicketView>& views);
