#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Plot.hpp"
#include <vector>

namespace Mandelbrot {
	PlotResult PlotApprox(const Complex& c, const Complex& cRef,
						  const std::vector<Complex>& referenceOrbit);

	PlotResult PlotHighPrec(BigComplex& c, std::vector<Complex>& referenceOrbit);
	void PlotBuffer(std::vector<PlotResult>& buf, int Xaxx, int Ymax);
}
