#include "Fractals/Mandelbrot.hpp"
#include "Controls.hpp"
#include "Draw.hpp"
#include <gmp.h>
#include <thread>

using namespace Mandelbrot;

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

__attribute__((noinline))
PlotResult Mandelbrot::PlotApprox(const Complex& delta, const std::vector<Complex>& referenceOrbit) {

    PlotResult result = {.Converge = false, .Iterations = 0};
    //if (c.MagnitudeSq() > 4.0) { return result; } 

    uint64_t iter = std::min<uint64_t>(1000 + zoom.get_d() / 10, referenceOrbit.size());

    Complex eps = {0, 0}; // eps_0 = 0
	
	for (uint64_t i = 0; i < iter; i++) {
		// eps = Z * eps * 2 + eps^2 + delta;
		// can be rewritten as eps(2Z + eps) + delta; for 1 single multiplication
		//
		Complex Ze = referenceOrbit[i] + eps;
		if (Ze.MagnitudeSq() > 4.0) return result;
		
		eps *= (referenceOrbit[i]*2.0 + eps);
		eps += delta;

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

void PlotLine(std::vector<PlotResult>& buf, int screenY, std::vector<Complex>& referenceOrbit, BigComplex& cRefApprox) {
	int lineStartIdx = scrWidth * screenY;

	mpf_class realRatio = 1.0/scrWidth * 4.0 * TERM_FONT_RATIO / zoom;
	mpf_class imagRatio = 1.0/scrHeight * 4.0 / zoom;

    mpf_class imag = (screenY - scrHeight / 2.0) * imagRatio + posY;
	mpf_class real = (0 - scrWidth / 2.0) * realRatio + posX;

    for (int screenX = 0; screenX < scrWidth; screenX++) {
		// get complex number
		mpf_t deltaReal, deltaImag;
		mpf_init(deltaReal); mpf_init(deltaImag);

		mpf_sub(deltaReal, real.get_mpf_t(), cRefApprox.real);
		mpf_sub(deltaImag, imag.get_mpf_t(), cRefApprox.imag);
		Complex delta = { mpf_get_d(deltaReal), mpf_get_d(deltaImag)};

        PlotResult result = Mandelbrot::PlotApprox(delta, referenceOrbit);
        buf[lineStartIdx + screenX] = std::move(result);

		real += realRatio;
    }
}

void Mandelbrot::PlotBuffer(std::vector<PlotResult>& buf, std::vector<Complex>& refPoint, BigComplex& cRefApprox) {
    // compute points
    std::vector<std::thread> threads = {};
    threads.reserve(scrHeight);

	for (int screenY = 0; screenY < scrHeight; screenY++) {
		std::thread t(PlotLine, std::ref(buf), screenY, std::ref(refPoint), std::ref(cRefApprox));
        threads.emplace_back(std::move(t));
	}

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable()) t.join();
    }
}
