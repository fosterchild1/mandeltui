#include "Classes/BigComplex.hpp"
#include <gmpxx.h>

BigComplex::BigComplex(double re, double im) {
	mpf_init_set_d(real, re); mpf_init_set_d(imag, im);
}

void BigComplex::Magnitude(mpf_t result) {
	mpf_t imagSq; mpf_init(imagSq);

	mpf_mul(result, real, real); // a^2
	mpf_mul(imagSq, imag, imag);
	
	mpf_add(result, result, imagSq); // a^2 + b^2
	mpf_sqrt(result, result); // sqrt(a^2 + b^2)
	
	mpf_clear(imagSq);
}

void BigComplex::MagnitudeSq(mpf_t result) {
	mpf_t imagSq; mpf_init(imagSq);

	mpf_mul(result, real, real); // a^2
	mpf_mul(imagSq, imag, imag);
	
	mpf_add(result, result, imagSq); // a^2 + b^2

	mpf_clear(imagSq);
}

void BigComplex::Square() {
	mpf_t ri; mpf_t ra;
	mpf_init_set(ri, real); mpf_init_set(ra, real);
	mpf_mul(ri, ri, imag); // ri = real * imag

	// (real + imag)(real - imag)
	mpf_add(ra, real, imag); // ra = real + imag
	mpf_sub(real, real, imag); // real = real - imag
	mpf_mul(real, real, ra); // real = (real + imag)(real - imag) = real^2 - imag^2
	
	mpf_mul_2exp(imag, ri, 1); // imag = ri * 2
	mpf_clear(ri);
}
