#include "Criterion.hpp"
#include <stdexcept>

AgeAndPressureCriterion::AgeAndPressureCriterion(int min_age, double max_pressure) : min_age_(min_age), max_pressure_(max_pressure) {
    if (min_age < 0) {
        throw std::invalid_argument("Минимальный возраст в критерии не может быть отрицательным");
    }
    if (max_pressure < 0.0) {
        throw std::invalid_argument("Порог давления в критерии не может быть отрицательным");
    }
}

bool AgeAndPressureCriterion::matches(const Patient& patient) const {
    return patient.age() >= min_age_ && patient.pressure() > max_pressure_;
}

bool AllPatientsCriterion::matches(const Patient&) const {
    return true;
}