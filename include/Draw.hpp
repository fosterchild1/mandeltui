#pragma once

#include <cstdint>

typedef struct {
	uint8_t R;
	uint8_t G;
	uint8_t B;
} Color3;

void DrawMandelbrot();
