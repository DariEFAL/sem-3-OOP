#pragma once
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "Ticket.hpp"

class TicketFactory {
public:
    using Creator = std::function<std::unique_ptr<Ticket>(int id, int flight_id, std::string passenger)>;

    void register_type(const std::string& type_key, Creator creator);
    std::unique_ptr<Ticket> create(const std::string& type_key,
                                   int id,
                                   int flight_id,
                                   std::string passenger) const;
    std::vector<std::string> registered_types() const;

private:
    std::map<std::string, Creator> creators_;
};
