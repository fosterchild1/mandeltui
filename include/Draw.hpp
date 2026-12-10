#pragma once

#include <cstdint>

// Priorities
typedef enum {
	CONTINUE = -999,
	DIVERGE = 1,
	CONVERGE = 999,
} STEP_RESULT;

typedef struct {
	bool Converge;
	uint64_t Iterations;
} PlotResult;
void DrawMandelbrot();
