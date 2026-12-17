#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Plot.hpp"
#include <vector>

namespace Mandelbrot {
	PlotResult PlotApprox(const Complex& delta, const std::vector<Complex>& referenceOrbit);

	PlotResult PlotHighPrec(BigComplex& c, std::vector<Complex>& referenceOrbit);

	void PlotBuffer(std::vector<PlotResult>& buf, std::vector<Complex>& refPoint, BigComplex& cRefApprox);
}
