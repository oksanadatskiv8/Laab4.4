#pragma once
#include "Pair.h"

class FuzzyNumber : public Pair {
    double r; // Додаткове поле для правої похибки
public:
    // first відповідає за x, second відповідає за l
    FuzzyNumber(double x = 0, double l = 0, double r = 0);

    Pair* operator+(const Pair* p) const override;
    Pair* operator-(const Pair* p) const override;
    Pair* operator*(const Pair* p) const override;
    Pair* operator/(const Pair* p) const override;

    void Input() override;
    void Output() const override;
};
