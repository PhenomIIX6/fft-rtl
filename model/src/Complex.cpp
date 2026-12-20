#include "Complex.hpp"
#include "IComplexFactory.hpp"

Complex::Complex(const Fixedpoint& re, const Fixedpoint& im)
    : re(re), im(im) {}

Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.re + b.re, a.im + b.im);
}

Complex operator-(const Complex& a, const Complex& b) {
    return Complex(a.re - b.re, a.im - b.im);
}

Complex operator-(const Complex& a) {
    return Complex(-a.re, -a.im);
}

Complex negateModulo(const Complex& value) {
    return Complex(negateModulo(value.re), negateModulo(value.im));
}

Complex operator*(const Complex& a, const Complex& b) {
    const Format fa = a.re.getFormat();
    const Format fb = b.re.getFormat();
    const Format productFmt{
        fa.width() + fb.width(),
        fa.intWidth() + fb.intWidth()
    };

    const mpz_class are = a.re.get();
    const mpz_class aim = a.im.get();
    const mpz_class bre = b.re.get();
    const mpz_class bim = b.im.get();

    return Complex(
        Fixedpoint(are * bre - aim * bim, productFmt),
        Fixedpoint(are * bim + aim * bre, productFmt)
    );
}

std::pair<Complex, Complex> butterfly(
    const IComplexFactory& factory,
    const std::pair<Complex, Complex>& old,
    const std::pair<Complex, Complex>& tw) 
{
    const Complex& oldLeft = old.first;
    const Complex& oldRight = old.second;

    Complex newLeft = oldLeft + tw.first * oldRight;
    Complex newRight = oldLeft + tw.second * oldRight;

    return {factory.create(newLeft), factory.create(newRight)};
}
