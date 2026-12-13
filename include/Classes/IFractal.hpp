#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include "Plot.hpp"

#define UNLIKELY [[unlikely]]

constexpr float TERM_FONT_RATIO = 1.4; // characters are taller than they are wide

class IFractal {
public:
	virtual PlotResult PlotComplex(Complex& c) const = 0;
	virtual PlotResult PlotHighPrec(BigComplex& c) const = 0;
	virtual void PlotBuffer(std::vector<PlotResult>& buf, int maxX, int maxY) const = 0;
};
