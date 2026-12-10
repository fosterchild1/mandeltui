#include "Classes/Complex.hpp"
#include "Draw.hpp"
#include "Controls.hpp"
#include <immintrin.h>
#include <thread>
#include <vector>
#include <ncurses.h>

#define UNLIKELY [[unlikely]]

const int THREAD_COUNT = std::thread::hardware_concurrency();

inline constexpr void SetFlag(STEP_RESULT& flag, STEP_RESULT value) {
	flag = (flag > value ? flag : value);
}

inline void RecursiveStep(Complex& hare, const Complex& tortoise, const Complex& c, STEP_RESULT& flag) {
	hare.Square(); hare += c;

	if (tortoise == hare) UNLIKELY { SetFlag(flag, STEP_RESULT::CONVERGE); return; }

	if (hare.MagnitudeSq() > 4.0) { SetFlag(flag, STEP_RESULT::DIVERGE); return; }
}

bool IsInside(Complex c) {
	if (c.MagnitudeSq() > 4.0) return false;

	int iter = 1000 + zoom/10;

	// uses brents cycle algorithm to detect cycles	
	int power = 4; // start at 4, because loop unrolls 4x
	Complex tortoise = c;	  // z_0
	Complex hare = c * c + c; // z_1
	
	int i = 0;
	STEP_RESULT flag = STEP_RESULT::CONTINUE;
	while (i < iter) {
		if (i >= power) UNLIKELY {
			tortoise = hare;
			power *= 2;
		}

		RecursiveStep(hare, tortoise, c, flag);
		RecursiveStep(hare, tortoise, c, flag);
		RecursiveStep(hare, tortoise, c, flag);
		RecursiveStep(hare, tortoise, c, flag);

		if (flag == STEP_RESULT::DIVERGE) UNLIKELY return false;
		else if (flag == STEP_RESULT::CONVERGE) return true;

		i += 4;
	}

	return true;
}

void DrawLine(int screenX, int maxX, int maxY) {
	for (int screenY = 0; screenY < maxY; screenY++) {
		double real = (screenX - maxX / 2.0) / maxX * 4.0 / zoom + posX;
		double imag = (screenY - maxY / 2.0) / maxY * 4.0 / zoom + posY;

		Complex c = {real, imag};
		if (!IsInside(c)) continue;

		mvaddch(screenY, screenX, '+');
	}
}

void DrawMandelbrot() {
	int maxX = 0, maxY = 0;
	getmaxyx(stdscr, maxY, maxX);

	// double delta = zoom/100;
	// double screenRatio = 30/zoom;
	mvprintw(10, 10, "%.9f", zoom);

	std::vector<std::thread> threads = {};
	threads.reserve(maxX);

	for (int screenX = 0; screenX < maxX; screenX++) {
		std::thread t(DrawLine, screenX, maxX, maxY);
		threads.emplace_back(std::move(t));
	}

	for (std::thread& t : threads) {
		if (t.joinable()) t.join();
	}
}
