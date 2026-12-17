#include "Fractals/Mandelbrot.hpp"
#include "Draw.hpp"
#include "Plot.hpp"
#include "Controls.hpp"
#include <math.h>
#include <ncurses.h>
#include <vector>

std::vector<PlotResult> screenBuf;
std::vector<chtype> drawBuf;

int scrWidth, scrHeight;

Color3 HSVToRGB(float h, float s, float v) {
	// normalize hue
	h = fmod(h, 360.0f);
    if (h < 0.0f) h += 360.0f;

    float c = v * s;
    float x = c * (1.0f - fabs(fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = v - c;

    float r1 = 0.0f, g1 = 0.0f, b1 = 0.0f;

    if (h < 60.0f) {
        r1 = c; g1 = x; b1 = 0.0f;
    } else if (h < 120.0f) {
        r1 = x; g1 = c; b1 = 0.0f;
    } else if (h < 180.0f) {
        r1 = 0.0f; g1 = c; b1 = x;
    } else if (h < 240.0f) {
        r1 = 0.0f; g1 = x; b1 = c;
    } else if (h < 300.0f) {
        r1 = x; g1 = 0.0f; b1 = c;
    } else {
        r1 = c; g1 = 0.0f; b1 = x;
    }

	Color3 out;
    out.R = (uint8_t)(round((r1 + m) * 255.0f));
    out.G = (uint8_t)(round((g1 + m) * 255.0f));
    out.B = (uint8_t)(round((b1 + m) * 255.0f));
    return out;
}

bool init = false;
void InitColors() {
    if (init) return;
    init = true;

    init_color(1, 0, 0, 0);
    init_pair(1, 1, 1);

    for (int i = 2; i <= COLORS; i++) {
        int a = i;
		Color3 rgb = HSVToRGB(a, 0.5, 0.7);
        init_color(i, rgb.R * 1000 / 255, rgb.G * 1000 / 255, rgb.B * 1000 / 255);
        init_pair(i, i, i);
    }
}
void DrawBuffer(std::vector<PlotResult>& buf) {
	// draw one line at a time
    for (int screenY = 0; screenY < scrHeight; screenY++) {
		drawBuf.resize(scrWidth);	
		for (int screenX = 0; screenX < scrWidth; screenX++) {
            int idx = scrWidth * screenY + screenX;
            PlotResult result = buf[idx];

            int colorId = (result.Iterations % COLORS) + 2;
            if (result.Converge)
				colorId = 1;

			drawBuf[screenX] = '+' | COLOR_PAIR(colorId);
        }
		mvaddchnstr(screenY, 0, drawBuf.data(), drawBuf.size());
    }
}

void DrawFractal() {
    InitColors();
    getmaxyx(stdscr, scrHeight, scrWidth);

	// plot fractal
	mpf_set_default_prec(log2(zoom.get_d()));

	auto [refPoint, cRefApprox] = FindInitialRefPoint();
	
	screenBuf.resize(scrWidth * scrHeight);
	Mandelbrot::PlotBuffer(screenBuf, refPoint, cRefApprox);

    // draw result
    DrawBuffer(screenBuf);

    mvprintw(10, 10, "%.2f", zoom.get_d());
}
