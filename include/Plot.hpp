#pragma once

#include "Classes/Complex.hpp"
#include "Classes/BigComplex.hpp"
#include <cstdint>
#include <vector>

#define UNLIKELY [[unlikely]]

constexpr float TERM_FONT_RATIO = 1.4; // characters are taller than they are wide

// Priorities
typedef enum {
	CONTINUE = -99912345,
	DIVERGE = 1,
	CONVERGE = 999123456,
} STEP_RESULT;

typedef struct {
	bool Converge;
	uint64_t Iterations;
} PlotResult;

std::tuple<std::vector<Complex>, BigComplex> FindInitialRefPoint();

void PlotBuffer(std::vector<PlotResult>& buf, std::vector<Complex>& refPoint, BigComplex& cRefApprox);
