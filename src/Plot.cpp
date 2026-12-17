#include "Classes/BigComplex.hpp"
#include "Fractals/Mandelbrot.hpp"
#include "Plot.hpp"
#include "Draw.hpp"
#include "Controls.hpp"
#include <thread>

std::tuple<std::vector<Complex>, BigComplex> FindInitialRefPoint() {
	// TODO : refactor loop
	uint64_t maxRefIteration = 0;
	BigComplex cRefApprox = {0, 0};
	std::vector<Complex> refPoint;

    for (int screenY = 0; screenY < scrHeight; screenY++) {
		mpf_class realRatio = 1.0/scrWidth * 4.0 * TERM_FONT_RATIO / zoom;
		mpf_class imagRatio = 1.0/scrHeight * 4.0 / zoom;

		mpf_class imag = (screenY - scrHeight / 2.0) * imagRatio + posY;
		mpf_class real = (0 - scrWidth / 2.0) * realRatio + posX;
		
		// reference orbit
		mpf_class realRef = real + realRatio * scrWidth/2;
		BigComplex cRef = {0, 0};
		mpf_set(cRef.real, realRef.get_mpf_t()); mpf_set(cRef.imag, imag.get_mpf_t());
		Complex cRefApprox2 = {mpf_get_d(cRef.real), mpf_get_d(cRef.imag)};
		std::vector<Complex> referenceOrbit = {{0, 0}, cRefApprox2};

		PlotResult r = Mandelbrot::PlotHighPrec(cRef, referenceOrbit);
		if (r.Iterations > maxRefIteration) {
			maxRefIteration = r.Iterations;
			refPoint = std::move(referenceOrbit);
			cRefApprox = cRef;
		}
    }

	return std::make_tuple(std::move(refPoint), std::move(cRefApprox));
}

void PlotBuffer(std::vector<PlotResult>& buf, std::vector<Complex>& refPoint, BigComplex& cRefApprox) {
	// compute points
    std::vector<std::thread> threads = {};
    threads.reserve(scrHeight);

	for (int screenY = 0; screenY < scrHeight; screenY++) {
		std::thread t(Mandelbrot::PlotLine, std::ref(buf), screenY, std::ref(refPoint), std::ref(cRefApprox));
        threads.emplace_back(std::move(t));
	}

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable()) t.join();
    }
}
