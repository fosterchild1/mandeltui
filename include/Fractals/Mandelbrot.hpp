#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Plot.hpp"
#include <vector>

namespace Mandelbrot {
	PlotResult PlotComplex(Complex& c);
	PlotResult PlotHighPrec(BigComplex& c);
	void PlotBuffer(std::vector<PlotResult>& buf, int Xaxx, int Ymax);
}
