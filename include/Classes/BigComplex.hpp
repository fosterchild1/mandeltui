#pragma once

#include <gmpxx.h>

// TODO: auxiliary variables, so we dont need to init and clear all the time
struct BigComplex {
    mpf_t real;
    mpf_t imag;

    BigComplex(double re, double im);

	~BigComplex() {
		mpf_clear(real); mpf_clear(imag);
	}

    void Magnitude(mpf_t result);

    void MagnitudeSq(mpf_t result);

	void Square();

	// Square from two already squared values
	/*void SquareCached(const double& realSq, const double& imagSq) {
		double ri = real * imag;
		real = realSq - imagSq;
		imag = ri + ri;
	}*/

    // Operations
    // Addition
    BigComplex& operator+=(const BigComplex& addend) {
		mpf_add(real, real, addend.real);
		mpf_add(imag, imag, addend.imag);
        return *this;
    }

    BigComplex& operator+=(const double& addend) {
        mpf_add_ui(real, real, addend); 
		return *this;
    }


    // Subtraction
    /*Complex& operator-=(const Complex& addend) {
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

    friend BigComplex operator+(BigComplex a, const BigComplex& b) { return a += b; };
    friend BigComplex operator+(BigComplex a, const double& b) { return a += b; };

    friend BigComplex operator-(BigComplex a, const BigComplex& b) { return a -= b; };
    friend BigComplex operator-(BigComplex a, const double& b) { return a -= b; };

    friend BigComplex operator*(BigComplex a, const BigComplex& b) { return a *= b; };
    friend BigComplex operator*(BigComplex a, const double& b) { return a *= b; };
	*/
};
