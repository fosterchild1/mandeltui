#include "Fractals/Mandelbrot.hpp"
#include "Controls.hpp"
#include <gmp.h>
#include <thread>

using namespace Mandelbrot;

static int maxX, maxY;

inline constexpr void SetFlag(STEP_RESULT &flag, STEP_RESULT value) {
    flag = (flag > value ? flag : value);
}

inline void RecursiveStep(BigComplex &hare, const BigComplex &tortoise,
                          const BigComplex &c, STEP_RESULT& flag,
						  std::vector<Complex>& referenceOrbit) {

	hare.RealSq(hare.scratch2);
	hare.ImagSq(hare.scratch3);
	
	mpf_t magSq; mpf_init(magSq);
	mpf_add(magSq, hare.scratch2, hare.scratch3);

    if (mpf_cmp_d(magSq, 4.0) > 0) { // MagnitudeSq() > 4.0
		mpf_clear(magSq);
        SetFlag(flag, STEP_RESULT::DIVERGE);
        return;
    }
	mpf_clear(magSq);

	hare.SquareCached(hare.scratch2, hare.scratch3);
    hare += c;

	Complex approx = { mpf_get_d(hare.real), mpf_get_d(hare.imag)};
	referenceOrbit.emplace_back(approx);

	if (tortoise == hare) UNLIKELY {
        SetFlag(flag, STEP_RESULT::CONVERGE);
        return;
    }
}

PlotResult Mandelbrot::PlotApprox(const Complex& c, const Complex& cRef, 
								  const std::vector<Complex>& referenceOrbit) {

    PlotResult result = {.Converge = false, .Iterations = 0};
    if (c.MagnitudeSq() > 4.0) { return result; } 

    uint64_t iter = std::min<uint64_t>(1000 + zoom.get_d() / 10, referenceOrbit.size());

    Complex eps = {0, 0}; // eps_0 = 0
	Complex delta = c - cRef;

	for (uint64_t i = 0; i < iter; i++) {
		double mag = (referenceOrbit[i] + eps).MagnitudeSq(); 
		if (mag > 4.0) return result;
		//if (mag < eps.MagnitudeSq()) {result.Converge = true; return result;}

		eps = referenceOrbit[i]*eps*2.0 + eps*eps + delta;
		result.Iterations++;
    }

    result.Converge = true;
    return result;
}

PlotResult Mandelbrot::PlotHighPrec(BigComplex& c, std::vector<Complex>& referenceOrbit) {
	PlotResult result = {.Converge = false, .Iterations = 0};

	c.MagnitudeSq(c.scratch2); // c.magnitude > 2
	if (mpf_cmp_d(c.scratch2, 4.0) > 0) { return result; }

	uint64_t iter = 1000 + zoom.get_d() / 10;

	uint64_t power = 4;
	BigComplex tortoise = c;
	BigComplex hare = c;

    STEP_RESULT flag = STEP_RESULT::CONTINUE;
    while (result.Iterations < iter) {
        if (result.Iterations >= power) UNLIKELY {
            tortoise = hare;
            power *= 2;
        }

        RecursiveStep(hare, tortoise, c, flag, referenceOrbit);
        RecursiveStep(hare, tortoise, c, flag, referenceOrbit);
        RecursiveStep(hare, tortoise, c, flag, referenceOrbit);
	    RecursiveStep(hare, tortoise, c, flag, referenceOrbit);

        if (flag == STEP_RESULT::DIVERGE) UNLIKELY return result;
        else if (flag == STEP_RESULT::CONVERGE) { result.Converge = true; return result; }

        result.Iterations += 4;
    }

    result.Converge = true;
    return result;
}

void PlotLine(std::vector<PlotResult>& buf, int screenY, std::vector<Complex>& referenceOrbit, Complex& cRefApprox) {
	int lineStartIdx = maxX * screenY;

	mpf_class realRatio = 1.0/maxX * 4.0 * TERM_FONT_RATIO / zoom;
	mpf_class imagRatio = 1.0/maxY * 4.0 / zoom;

    mpf_class imag = (screenY - maxY / 2.0) * imagRatio + posY;
	mpf_class real = (0 - maxX / 2.0) * realRatio + posX;

    for (int screenX = 0; screenX < maxX; screenX++) {
		// get complex number
		Complex c = {real.get_d(), imag.get_d()};

        PlotResult result = Mandelbrot::PlotApprox(c, cRefApprox, referenceOrbit);;
        buf[lineStartIdx + screenX] = std::move(result);

		real += realRatio;
    }
}
#include <iostream>
void Mandelbrot::PlotBuffer(std::vector<PlotResult>& buf, int Xmax, int Ymax) {
	maxX = Xmax; maxY = Ymax;

	mpf_set_default_prec(log2(zoom.get_d()));
	
    // compute points
    std::vector<std::thread> threads = {};
    threads.reserve(maxX);

	uint64_t maxRefIteration = 0;
	std::vector<Complex> refOrbit;
	Complex cRefApprox = {0, 0};

    for (int screenY = 0; screenY < maxY; screenY++) {
		mpf_class realRatio = 1.0/maxX * 4.0 * TERM_FONT_RATIO / zoom;
		mpf_class imagRatio = 1.0/maxY * 4.0 / zoom;

		mpf_class imag = (screenY - maxY / 2.0) * imagRatio + posY;
		mpf_class real = (0 - maxX / 2.0) * realRatio + posX;
		
		// reference orbit 
		mpf_class realRef = real + realRatio * maxX/2;
		BigComplex cRef = {0, 0};
		mpf_set(cRef.real, realRef.get_mpf_t()); mpf_set(cRef.imag, imag.get_mpf_t());
		Complex cRefApprox2 = {mpf_get_d(cRef.real), mpf_get_d(cRef.imag)};
		std::vector<Complex> referenceOrbit = {{0, 0}, cRefApprox2};
		PlotResult r = Mandelbrot::PlotHighPrec(cRef, referenceOrbit);
		if (r.Iterations > maxRefIteration) {
			maxRefIteration = r.Iterations;
			refOrbit = std::move(referenceOrbit);
			cRefApprox = cRefApprox2;
		}
    }

	std::cout << maxRefIteration << '\n';
	for (int screenY = 0; screenY < maxY; screenY++) {
		std::thread t(PlotLine, std::ref(buf), screenY, std::ref(refOrbit), std::ref(cRefApprox));
        threads.emplace_back(std::move(t));
	}

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable()) t.join();
    }
}
