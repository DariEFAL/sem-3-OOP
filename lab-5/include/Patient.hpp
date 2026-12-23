#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>

class Patient {
private:
    std::string surname_;
    int age_;
    double pressure_;

    static inline std::size_t alive_count_ = 0;

public:
    Patient(std::string surname, int age, double pressure);
    Patient(const Patient& other);
    Patient(Patient&& other) noexcept;
    Patient& operator=(const Patient& other) = default;
    Patient& operator=(Patient&& other) noexcept = default;
    ~Patient();

    static Patient make_key_sample(int age);

    const std::string& surname() const noexcept;
    int age() const noexcept;
    double pressure() const noexcept;

    bool operator<(const Patient& other) const noexcept;
    bool operator==(const Patient& other) const noexcept;

    static std::size_t alive_count() noexcept;
};

std::ostream& operator<<(std::ostream& os, const Patient& patient);