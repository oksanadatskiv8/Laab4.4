#include "FuzzyNumber.h"
#include <iostream>

using namespace std;

FuzzyNumber::FuzzyNumber(double x, double l, double r) : Pair(x, l), r(r) {}

Pair* FuzzyNumber::operator+(const Pair* p) const {
    const FuzzyNumber* fn = dynamic_cast<const FuzzyNumber*>(p);
    if (!fn) return nullptr;

    double x_res = first + fn->first;
    double l_res = second + fn->second;
    double r_res = r + fn->r;

    return new FuzzyNumber(x_res, l_res, r_res);
}

Pair* FuzzyNumber::operator-(const Pair* p) const {
    const FuzzyNumber* fn = dynamic_cast<const FuzzyNumber*>(p);
    if (!fn) return nullptr;

    double x_res = first - fn->first;
    double l_res = second + fn->second;
    double r_res = r + fn->r;

    return new FuzzyNumber(x_res, l_res, r_res);
}

Pair* FuzzyNumber::operator*(const Pair* p) const {
    const FuzzyNumber* fn = dynamic_cast<const FuzzyNumber*>(p);
    if (!fn) return nullptr;

    double xA = first, lA = second, rA = r;
    double xB = fn->first, lB = fn->second, rB = fn->r;

    double x_res = xA * xB;
    double l_res = xB * lA + xA * lB + lA * lB;
    double r_res = xB * rA + xA * rB + rA * rB;

    return new FuzzyNumber(x_res, l_res, r_res);
}

Pair* FuzzyNumber::operator/(const Pair* p) const {
    const FuzzyNumber* fn = dynamic_cast<const FuzzyNumber*>(p);
    if (!fn) return nullptr;

    double xA = first, lA = second, rA = r;
    double xB = fn->first, lB = fn->second, rB = fn->r;

    if (xB == 0 || (xB + rB) == 0 || (xB - lB) == 0) {
        cout << "Помилка ділення на нуль!" << endl;
        return new FuzzyNumber();
    }

    double cl = (xA - lA) / (xB + rB);
    double cx = xA / xB;
    double cr = (xA + rA) / (xB - lB);

    // Перераховуємо l та r для нового об'єкта, оскільки він очікує похибки, а не самі межі
    double l_res = cx - cl;
    double r_res = cr - cx;

    return new FuzzyNumber(cx, l_res, r_res);
}

void FuzzyNumber::Input() {
    cout << "Введіть x (центр): "; cin >> first;
    cout << "Введіть l (ліва похибка): "; cin >> second;
    cout << "Введіть r (права похибка): "; cin >> r;
}

void FuzzyNumber::Output() const {
    // Формат: (x - l, x, x + r)
    cout << "(" << (first - second) << ", " << first << ", " << (first + r) << ")";
}