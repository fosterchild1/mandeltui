#include "Classes/BigComplex.hpp"
#include <gmpxx.h>

void InitScratchSpace(BigComplex& c) {
	mpf_init(c.scratch1); mpf_init(c.scratch2); mpf_init(c.scratch3);
}

BigComplex::BigComplex(double re, double im) {
	mpf_init_set_d(real, re); mpf_init_set_d(imag, im);
	InitScratchSpace(*this);
}

BigComplex::BigComplex(const BigComplex& ref) {
	mpf_init_set(real, ref.real); mpf_init_set(imag, ref.imag);
	InitScratchSpace(*this);
}

BigComplex& BigComplex::operator=(const BigComplex& ref) {
	mpf_set(real, ref.real); mpf_set(imag, ref.imag);
	return *this;
}

void BigComplex::Magnitude(mpf_t result) {
	mpf_init(result);

	mpf_mul(result, real, real); // a^2
	mpf_mul(scratch1, imag, imag);
	
	mpf_add(result, result, scratch1); // a^2 + b^2
	mpf_sqrt(result, result); // sqrt(a^2 + b^2)
}

void BigComplex::MagnitudeSq(mpf_t result) {
	mpf_mul(result, real, real); // a^2
	mpf_mul(scratch1, imag, imag);
	
	mpf_add(result, result, scratch1); // a^2 + b^2
}

void BigComplex::Square() {
	// ri = scratch1
	// ra = scratch2
	mpf_mul(scratch1, scratch1, imag); // ri = real * imag

	// (real + imag)(real - imag)
	mpf_add(scratch2, real, imag); // ra = real + imag
	mpf_sub(real, real, imag); // real = real - imag
	mpf_mul(real, real, scratch2); // real = (real + imag)(real - imag) = real^2 - imag^2
	
	mpf_mul_2exp(imag, scratch1, 1); // imag = ri * 2
}

void BigComplex::RealSq(mpf_t result) {
	mpf_mul(result, real, real);
}

void BigComplex::ImagSq(mpf_t result) {
	mpf_mul(result, imag, imag);
}

void BigComplex::SquareCached(const mpf_t realSq, const mpf_t imagSq) {
	mpf_mul(scratch1, real, imag); // scratch1 = real * imag
	
	mpf_sub(real, realSq, imagSq); // real = realSq - imagSq
	mpf_mul_2exp(imag, scratch1, 1); // imag = scratch1 * 2
}

BigComplex& BigComplex::operator*=(const BigComplex& factor) {
	mpf_t r; mpf_t i; mpf_t r2; mpf_init(r); mpf_init(i); mpf_init_set(r2, real);

	mpf_mul(r, real, factor.real);
	mpf_mul(i, imag, factor.imag);
	mpf_sub(real, r, i); // real = real * factor.real - imag * factor.imag

	mpf_mul(r, r2, factor.imag);
	mpf_mul(i, imag, factor.real);
	mpf_add(imag, r, i); // imag = r * factor.imag + imag * factor.real;

	mpf_clear(r); mpf_clear(i); mpf_clear(r2);
    return *this;
}
