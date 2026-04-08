#pragma once
#include <iostream>

class Pair {
protected:
    // Поля, які використовуються нащадками
    // Для Complex: first = real, second = imag
    // Для FuzzyNumber: first = x, second = l
    double first;
    double second;

public:
    Pair(double f = 0, double s = 0) : first(f), second(s) {}
    virtual ~Pair() {}

    // Віртуальні арифметичні операції (за прикладом з методички приймають вказівник)
    virtual Pair* operator+(const Pair* p) const = 0;
    virtual Pair* operator-(const Pair* p) const = 0;
    virtual Pair* operator*(const Pair* p) const = 0;
    virtual Pair* operator/(const Pair* p) const = 0;

    // Чисті віртуальні функції вводу/виводу
    virtual void Input() = 0;
    virtual void Output() const = 0;
};
