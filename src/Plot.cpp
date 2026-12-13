#include "Plot.hpp"
#include "Classes/Fractal.hpp"
#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Controls.hpp"
#include <thread>
#include <gmpxx.h>

inline constexpr void SetFlag(STEP_RESULT &flag, STEP_RESULT value) {
    flag = (flag > value ? flag : value);
}

inline void RecursiveStep(Complex &hare, const Complex &tortoise,
                          const Complex &c, STEP_RESULT &flag) {

	double realSq = hare.real * hare.real;
	double imagSq = hare.imag * hare.imag;

    if (realSq + imagSq > 4.0) { // MagnitudeSq() > 4.0
        SetFlag(flag, STEP_RESULT::DIVERGE);
        return;
    }
	
	hare.SquareCached(realSq, imagSq);
    hare += c;

	if (tortoise == hare) UNLIKELY {
        SetFlag(flag, STEP_RESULT::CONVERGE);
        return;
    }
}

__attribute__((noinline)) // temp
PlotResult PlotComplex(Complex& c) {
    PlotResult result = {.Converge = false, .Iterations = 0};
    if (c.MagnitudeSq() > 4.0) { return result; } 

    uint64_t iter = 1000 + zoom / 10;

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

PlotResult PlotHighPrec(BigComplex& c) {

}

void PlotLine(std::vector<PlotResult>& buf, int screenY,
			  int maxX, int maxY) {

	int lineStartIdx = maxX * screenY;

	double realRatio = 1.0/maxX * 4.0 * TERM_FONT_RATIO / zoom;
	double imagRatio = 1.0/maxY * 4.0 / zoom;

    for (int screenX = 0; screenX < maxX; screenX++) {
        double real = (screenX - maxX / 2.0) * realRatio + posX;
        double imag = (screenY - maxY / 2.0) * imagRatio + posY;

        Complex c = {real, imag};
        PlotResult result;
		if (real < -2 || real > 0.5 || imag < -1.25 || imag > 1.25) // outside the set
			result = {.Converge = false, .Iterations = 0};
		else 
			result = PlotComplex(c);

        buf[lineStartIdx + screenX] = std::move(result);
    }
}

void PlotBuffer(std::vector<PlotResult>& buf, int maxX, int maxY) {
    // compute points
    std::vector<std::thread> threads = {};
    threads.reserve(maxX);
     
    for (int screenY = 0; screenY < maxY; screenY++) {
        std::thread t(PlotLine, std::ref(buf), screenY, maxX, maxY);
        threads.emplace_back(std::move(t));
    }

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable()) t.join();
    }
}
