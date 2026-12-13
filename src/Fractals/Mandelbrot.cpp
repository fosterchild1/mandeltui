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
                          const BigComplex &c, STEP_RESULT& flag) {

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

	if (tortoise == hare) UNLIKELY {
        SetFlag(flag, STEP_RESULT::CONVERGE);
        return;
    }
}

PlotResult Mandelbrot::PlotComplex(Complex& c) {
    PlotResult result = {.Converge = false, .Iterations = 0};
    if (c.MagnitudeSq() > 4.0) { return result; } 

    uint64_t iter = 1000 + zoom.get_d() / 10;

    // uses brents cycle algorithm to detect cycles
    uint64_t power = 4;       // start at 4, because loop unrolls 4x
    Complex tortoise = c;     // z_0
    Complex hare = c * c + c; // z_1

    STEP_RESULT flag = STEP_RESULT::CONTINUE;
    while (result.Iterations < iter) {
        if (result.Iterations >= power) UNLIKELY {
            tortoise = hare;
            power *= 2;
        }

        /*RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);
	    RecursiveStep(hare, tortoise, c, flag);
		*/
        if (flag == STEP_RESULT::DIVERGE) UNLIKELY return result;
        else if (flag == STEP_RESULT::CONVERGE) { result.Converge = true; return result; }

        result.Iterations += 4;
    }

    result.Converge = true;
    return result;
}

PlotResult Mandelbrot::PlotHighPrec(BigComplex& c) {
	PlotResult result = {.Converge = false, .Iterations = 0};

	c.MagnitudeSq(c.scratch1); // c.magnitude > 2
	if (mpf_cmp_d(c.scratch1, 4.0) > 0) { return result; }

	uint64_t iter = 1000 + zoom.get_d() / 10;

	uint64_t power = 4;
	BigComplex tortoise = c;
	BigComplex hare = c*c+c;

    STEP_RESULT flag = STEP_RESULT::CONTINUE;
    while (result.Iterations < iter) {
        if (result.Iterations >= power) UNLIKELY {
            tortoise = hare;
            power *= 2;
        }

        RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);
	    RecursiveStep(hare, tortoise, c, flag);

        if (flag == STEP_RESULT::DIVERGE) UNLIKELY return result;
        else if (flag == STEP_RESULT::CONVERGE) { result.Converge = true; return result; }

        result.Iterations += 4;
    }

    result.Converge = true;
    return result;
}

void PlotLine(std::vector<PlotResult>& buf, int screenY) {
	int lineStartIdx = maxX * screenY;

	mpf_class realRatio = 1.0/maxX * 4.0 * TERM_FONT_RATIO / zoom;
	mpf_class imagRatio = 1.0/maxY * 4.0 / zoom;

	BigComplex c = {0, 0}; // reuse c, imag and real to avoid allocations

    mpf_class imag = (screenY - maxY / 2.0) * imagRatio + posY;
	mpf_class real = (0 - maxX / 2.0) * realRatio + posX;

    for (int screenX = 0; screenX < maxX; screenX++) {
		// get complex number
		real += realRatio;
		mpf_set(c.real, real.get_mpf_t()); mpf_set(c.imag, imag.get_mpf_t());

        PlotResult result;
		if (real < -2 || real > 0.5 || imag < -1.25 || imag > 1.25) // outside the set
			result = {.Converge = false, .Iterations = 0};
		else 
			result = Mandelbrot::PlotHighPrec(c);

        buf[lineStartIdx + screenX] = std::move(result);
    }
}

void Mandelbrot::PlotBuffer(std::vector<PlotResult>& buf, int Xmax, int Ymax) {
	maxX = Xmax; maxY = Ymax;

	mpf_set_default_prec(log2(zoom.get_d()));
	
    // compute points
    std::vector<std::thread> threads = {};
    threads.reserve(maxX);
     
    for (int screenY = 0; screenY < maxY; screenY++) {
        std::thread t(PlotLine, std::ref(buf), screenY);
        threads.emplace_back(std::move(t));
    }

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable()) t.join();
    }
}
