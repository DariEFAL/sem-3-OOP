#include "Patient.hpp"
#include <iomanip>
#include <ostream>
#include <stdexcept>
#include <utility>

Patient::Patient(std::string surname, int age, double pressure) {
    if (surname.empty()) {
        throw std::invalid_argument("Фамилия пациента не может быть пустой");
    }
    if (age < 0 || age > 150) {
        throw std::invalid_argument("Некорректный возраст пациента");
    }
    if (pressure <= 0.0) {
        throw std::invalid_argument("Давление пациента должно быть больше 0");
    }

    surname_ = std::move(surname);
    age_ = age;
    pressure_ = pressure;
    ++alive_count_;
}

Patient::Patient(const Patient& other)
    : surname_(other.surname_), age_(other.age_), pressure_(other.pressure_) {
    ++alive_count_;
}

Patient::Patient(Patient&& other) noexcept
    : surname_(std::move(other.surname_)), age_(other.age_), pressure_(other.pressure_) {
    ++alive_count_;
}

Patient::~Patient() {
    --alive_count_;
}

Patient Patient::make_key_sample(int age) {
    return Patient("_key_sample_", age, 120.0);
}

const std::string& Patient::surname() const noexcept {
    return surname_;
}

int Patient::age() const noexcept {
    return age_;
}

double Patient::pressure() const noexcept {
    return pressure_;
}

bool Patient::operator<(const Patient& other) const noexcept {
    return age_ < other.age_;
}

bool Patient::operator==(const Patient& other) const noexcept {
    return age_ == other.age_;
}

std::size_t Patient::alive_count() noexcept {
    return alive_count_;
}

std::ostream& operator<<(std::ostream& os, const Patient& patient) {
    auto old_precision = os.precision();
    os << patient.surname() << ' '
       << patient.age() << ' '
       << std::setprecision(6) << patient.pressure()
       << std::setprecision(old_precision);
    return os;
}