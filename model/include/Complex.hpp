#pragma once

#include "Fixedpoint.hpp"

#include <utility>

class IComplexFactory;

class Complex {
public:
    Fixedpoint re, im;
    Complex(const Fixedpoint& re, const Fixedpoint& im);
};

Complex operator+(const Complex& a, const Complex& b);
Complex operator-(const Complex& a, const Complex& b);
Complex operator-(const Complex& a);
Complex operator*(const Complex& a, const Complex& b);
Complex negateModulo(const Complex& value);

std::pair<Complex, Complex> butterfly(
    const IComplexFactory& factory,
    const std::pair<Complex, Complex>& old,
    const std::pair<Complex, Complex>& tw);
