#pragma once
	
#include <cstdint>
#include <vector>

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

void PlotBuffer(std::vector<PlotResult>& buf, int maxX, int maxY);
