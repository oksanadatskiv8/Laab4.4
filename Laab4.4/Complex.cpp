#include "Complex.h"
#include <iostream>

using namespace std;

Complex::Complex(double real, double imag) : Pair(real, imag) {}

Pair* Complex::operator+(const Pair* p) const {
    const Complex* c = dynamic_cast<const Complex*>(p);
    if (!c) return nullptr;
    return new Complex(first + c->first, second + c->second);
}

Pair* Complex::operator-(const Pair* p) const {
    const Complex* c = dynamic_cast<const Complex*>(p);
    if (!c) return nullptr;
    return new Complex(first - c->first, second - c->second);
}

Pair* Complex::operator*(const Pair* p) const {
    const Complex* c = dynamic_cast<const Complex*>(p);
    if (!c) return nullptr;

    double r_res = first * c->first - second * c->second;
    double i_res = first * c->second + second * c->first;
    return new Complex(r_res, i_res);
}

Pair* Complex::operator/(const Pair* p) const {
    const Complex* c = dynamic_cast<const Complex*>(p);
    if (!c) return nullptr;

    double denom = c->first * c->first + c->second * c->second;
    if (denom == 0) {
        cout << "ѕомилка: д≥ленн€ на нуль!" << endl;
        return new Complex();
    }

    double r_res = (first * c->first + second * c->second) / denom;
    double i_res = (second * c->first - first * c->second) / denom;
    return new Complex(r_res, i_res);
}

void Complex::Input() {
    cout << "¬вед≥ть д≥йсну частину: "; cin >> first;
    cout << "¬вед≥ть у€вну частину: "; cin >> second;
}

void Complex::Output() const {
    cout << first;
    if (second >= 0) cout << " + " << second << "i";
    else cout << " - " << -second << "i";
}