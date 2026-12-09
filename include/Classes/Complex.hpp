#pragma once

#include <cmath>
#include <cstdint>
#include <functional>

class Complex {
public:
    double real;
    double imag;

    Complex(double re, double im)
        : real(re), imag(im) {};

    double Magnitude() {
        return std::hypot(real, imag);
    }

    // Operations
    // Addition
    Complex& operator+=(const Complex& addend) {
        real += addend.real; imag += addend.imag;
        return *this;
    }

    Complex& operator+=(const double& addend) {
        real += addend; return *this;
    }


    // Subtraction
    Complex& operator-=(const Complex& addend) {
        real -= addend.real; imag -= addend.imag;
        return *this;
    }

    Complex& operator-=(const double& addend) {
        real -= addend; return *this;
    }


    // Multiplication
    Complex& operator*=(const Complex& factor) {
        double r = real;
        real = real * factor.real - imag * factor.imag;
        imag = r * factor.imag + imag * factor.real; 
        return *this; 
    }

    Complex& operator*=(const double& factor) {
        real *= factor, imag *= factor; return *this;
    };

    // Comparison
    bool operator==(const Complex& rhs) const {
        return (real == rhs.real && imag == rhs.imag);
    }

    friend Complex operator+(Complex a, const Complex& b) { return a += b; };
    friend Complex operator+(Complex a, const double& b) { return a += b; };

    friend Complex operator-(Complex a, const Complex& b) { return a -= b; };
    friend Complex operator-(Complex a, const double& b) { return a -= b; };

    friend Complex operator*(Complex a, const Complex& b) { return a *= b; };
    friend Complex operator*(Complex a, const double& b) { return a *= b; };
};
