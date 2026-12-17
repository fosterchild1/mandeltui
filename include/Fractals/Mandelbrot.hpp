#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Plot.hpp"
#include <vector>

namespace Mandelbrot {
	PlotResult PlotApprox(const Complex& delta, const std::vector<Complex>& referenceOrbit);

	PlotResult PlotHighPrec(BigComplex& c, std::vector<Complex>& referenceOrbit);

	void PlotLine(std::vector<PlotResult>& buf, int screenY, std::vector<Complex>& referenceOrbit, BigComplex& cRefApprox);
}
