#pragma once

// Priorities
typedef enum {
	CONTINUE = -999,
	DIVERGE = 1,
	CONVERGE = 999,
} STEP_RESULT;

void DrawMandelbrot();
