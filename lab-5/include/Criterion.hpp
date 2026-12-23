#pragma once
#include "Patient.hpp"

class Criterion {
public:
    virtual bool matches(const Patient& patient) const = 0;
    virtual ~Criterion() = default;
};

class AgeAndPressureCriterion final : public Criterion {
private:
    int min_age_;
    double max_pressure_;
    
public:
    AgeAndPressureCriterion(int min_age, double max_pressure);
    bool matches(const Patient& patient) const override;
};

class AllPatientsCriterion final : public Criterion {
public:
    bool matches(const Patient& patient) const override;
};