#pragma once

#include <gmpxx.h>

// TODO: auxiliary variables, so we dont need to init and clear all the time
struct BigComplex {
    mpf_t real;
    mpf_t imag;

	mpf_t scratch1;
	mpf_t scratch2;
	mpf_t scratch3;

    BigComplex(double re, double im);
	BigComplex(const BigComplex& ref);

	~BigComplex() {
		mpf_clear(real); mpf_clear(imag); 
		mpf_clear(scratch1); mpf_clear(scratch2); mpf_clear(scratch3);
	}

    void Magnitude(mpf_t result);

    void MagnitudeSq(mpf_t result);

	void Square();

	void RealSq(mpf_t result);
	void ImagSq(mpf_t result);

	// Square from two already squared values
	void SquareCached(const mpf_t realSq, const mpf_t imagSq);

    // Operators
	// Copy
	BigComplex& operator=(const BigComplex& ref);
    
	// Addition
    BigComplex& operator+=(const BigComplex& addend) {
		mpf_add(real, real, addend.real);
		mpf_add(imag, imag, addend.imag);
        return *this;
    }

    BigComplex& operator+=(const double& addend) {
		mpf_init_set_d(scratch1, addend);
        mpf_add(real, real, scratch1);
		return *this;
    }


    // Subtraction
    BigComplex& operator-=(const BigComplex& addend) {
		mpf_sub(real, real, addend.real); 
		mpf_sub(imag, imag, addend.imag);
        return *this;
    }

    /*BigComplex& operator-=(const double& addend) {
        real -= addend; return *this;
    }*/


    // Multiplication
    BigComplex& operator*=(const BigComplex& factor);

    BigComplex& operator*=(const double& factor) {
		mpf_init_set_d(scratch1, factor);
        mpf_mul(real, real, scratch1);
		mpf_mul(imag, imag, scratch1);
		return *this;
    };

    // Comparison
    bool operator==(const BigComplex& rhs) const {
		return (mpf_cmp(real, rhs.real) == 0 && mpf_cmp(imag, rhs.imag) == 0);
    }

    friend BigComplex operator+(BigComplex a, const BigComplex& b) { return a += b; };
    friend BigComplex operator+(BigComplex a, const double& b) { return a += b; };
    friend BigComplex operator-(BigComplex a, const BigComplex& b) { return a -= b; };
    //friend BigComplex operator-(BigComplex a, const double& b) { return a -= b; };
    friend BigComplex operator*(BigComplex a, const BigComplex& b) { return a *= b; };
    friend BigComplex operator*(BigComplex a, const double& b) { return a *= b; };
};
