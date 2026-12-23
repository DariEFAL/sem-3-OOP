#pragma once
#include <stdexcept>
#include <string>
#include <utility>

struct Destination {
    int id;
    std::string city;
    std::string country;

    Destination(int id_val, std::string city_val, std::string country_val)
        : id(id_val), city(std::move(city_val)), country(std::move(country_val)) {
        if (id <= 0) {
            throw std::invalid_argument("ID направления должен быть > 0");
        }
        if (city.empty() || country.empty()) {
            throw std::invalid_argument("Город и страна не могут быть пустыми");
        }
    }
};

struct Flight {
    int id;
    int destination_id;
    std::string flight_number;
    double base_price;

    Flight(int id_val, int dest_id, std::string number, double price)
        : id(id_val),
          destination_id(dest_id),
          flight_number(std::move(number)),
          base_price(price) {
        if (id <= 0 || destination_id <= 0) {
            throw std::invalid_argument("ID рейса и направления должны быть > 0");
        }
        if (flight_number.empty()) {
            throw std::invalid_argument("Номер рейса не может быть пустым");
        }
        if (base_price <= 0.0) {
            throw std::invalid_argument("Базовая цена рейса должна быть > 0");
        }
    }
};
