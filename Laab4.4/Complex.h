#pragma once
#include "Pair.h"

class Complex : public Pair {
public:
    // first в≥дпов≥даЇ за д≥йсну частину (real), second - за у€вну (imag)
    Complex(double real = 0, double imag = 0);

    Pair* operator+(const Pair* p) const override;
    Pair* operator-(const Pair* p) const override;
    Pair* operator*(const Pair* p) const override;
    Pair* operator/(const Pair* p) const override;

    void Input() override;
    void Output() const override;
};
