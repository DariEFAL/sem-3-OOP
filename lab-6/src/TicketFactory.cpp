#include "TicketFactory.hpp"
#include <stdexcept>
#include <utility>

void TicketFactory::register_type(const std::string& type_key, Creator creator) {
    if (type_key.empty() || !creator) {
        throw std::invalid_argument("Некорректные параметры регистрации типа билета");
    }
    creators_[type_key] = std::move(creator);
}

std::unique_ptr<Ticket> TicketFactory::create(const std::string& type_key,
                                              int id,
                                              int flight_id,
                                              std::string passenger) const {
    auto it = creators_.find(type_key);
    if (it == creators_.end()) {
        throw std::invalid_argument("Неизвестный класс билета: " + type_key);
    }
    return it->second(id, flight_id, std::move(passenger));
}

std::vector<std::string> TicketFactory::registered_types() const {
    std::vector<std::string> keys;
    keys.reserve(creators_.size());
    for (const auto& [key, _] : creators_) {
        keys.push_back(key);
    }
    return keys;
}
