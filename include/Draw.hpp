#pragma once

#include <cstdint>

extern int scrWidth, scrHeight;

typedef struct {
	uint8_t R;
	uint8_t G;
	uint8_t B;
} Color3;

void DrawFractal();
