#pragma once
#include <iosfwd>
#include <string>

class Ticket {
public:
    Ticket(int id, int flight_id, std::string passenger_name);
    virtual ~Ticket() = default;

    int id() const noexcept;
    int flight_id() const noexcept;
    const std::string& passenger_name() const noexcept;
    void set_passenger_name(std::string new_name);

    virtual std::string class_name() const = 0;
    virtual double calculate_price(double base_price) const = 0;
    virtual std::string service_details() const = 0;

private:
    int id_;
    int flight_id_;
    std::string passenger_name_;
};

class EconomyTicket final : public Ticket {
public:
    EconomyTicket(int id, int flight_id, std::string passenger_name);

    std::string class_name() const override;
    double calculate_price(double base_price) const override;
    std::string service_details() const override;
};

class BusinessTicket final : public Ticket {
public:
    BusinessTicket(int id, int flight_id, std::string passenger_name);

    std::string class_name() const override;
    double calculate_price(double base_price) const override;
    std::string service_details() const override;
};
