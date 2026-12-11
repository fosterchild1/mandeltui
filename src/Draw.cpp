#include "Draw.hpp"
#include "Classes/Complex.hpp"
#include "Controls.hpp"
#include <immintrin.h>
#include <ncurses.h>
#include <thread>
#include <vector>

#define UNLIKELY [[unlikely]]

const int THREAD_COUNT = std::thread::hardware_concurrency();

std::vector<PlotResult> screenBuf;

bool init = false;
void InitColors() {
    if (init) return;
    init = true;

    init_color(1, 0, 0, 0);
    init_pair(1, 1, 1);

    for (int i = 2; i <= COLORS; i++) {
        int a = i;
        init_color(i, a * 1000 / 255, a * 1000 / 255, a * 1000 / 255);
        init_pair(i, i, i);
    }
}

inline constexpr void SetFlag(STEP_RESULT &flag, STEP_RESULT value) {
    flag = (flag > value ? flag : value);
}

inline void RecursiveStep(Complex &hare, const Complex &tortoise,
                          const Complex &c, STEP_RESULT &flag) {
    hare.Square();
    hare += c;

    if (tortoise == hare) UNLIKELY {
        SetFlag(flag, STEP_RESULT::CONVERGE);
        return;
    }

    if (hare.MagnitudeSq() > 4.0) {
        SetFlag(flag, STEP_RESULT::DIVERGE);
        return;
    }
}

PlotResult PlotComplex(Complex c) {
    PlotResult result = {.Converge = false, .Iterations = 0};
    if (c.MagnitudeSq() > 4.0) { return result; }
    

    uint64_t iter = 1000 + zoom / 10;

    // uses brents cycle algorithm to detect cycles
    uint64_t power = 4;       // start at 4, because loop unrolls 4x
    Complex tortoise = c;     // z_0
    Complex hare = c * c + c; // z_1

    STEP_RESULT flag = STEP_RESULT::CONTINUE;
    while (result.Iterations < iter) {
        if (result.Iterations >= power) UNLIKELY {
            tortoise = hare;
            power *= 2;
        }

        RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);
        RecursiveStep(hare, tortoise, c, flag);

        if (flag == STEP_RESULT::DIVERGE) UNLIKELY return result;
        else if (flag == STEP_RESULT::CONVERGE) { result.Converge = true; return result; }

        result.Iterations += 4;
    }

    result.Converge = true;
    return result;
}

void PlotLine(int screenX, int maxX, int maxY) {
    for (int screenY = 0; screenY < maxY; screenY++) {
        double real = (screenX - maxX / 2.0) / maxX * 4.0 * 1.4 / zoom + posX;
        double imag = (screenY - maxY / 2.0) / maxY * 4.0 / zoom + posY;

        Complex c = {real, imag};
        PlotResult result = PlotComplex(c);

        int idx = maxX * screenY + screenX;
        screenBuf.at(idx) = std::move(result);
    }
}

void DrawBuffer(std::vector<PlotResult>& buf, int maxX, int maxY) {
    for (int screenX = 0; screenX < maxX; screenX++) {
        for (int screenY = 0; screenY < maxY; screenY++) {
            int idx = maxX * screenY + screenX;
            PlotResult result = buf.at(idx);

            int colorId = (result.Iterations % COLORS) + 2;
            if (result.Converge)
                colorId = 1;
        
            mvaddch(screenY, screenX, '+' | COLOR_PAIR(colorId));
        }
    }
}

void DrawMandelbrot() {
    InitColors();
    int maxX = 0, maxY = 0;
    getmaxyx(stdscr, maxY, maxX);

    // compute points
    std::vector<std::thread> threads = {};
    threads.reserve(maxX);
    
    screenBuf.resize(maxX * maxY);

    for (int screenX = 0; screenX < maxX; screenX++) {
        std::thread t(PlotLine, screenX, maxX, maxY);
        threads.emplace_back(std::move(t));
    }

    // await threads
    for (std::thread &t : threads) {
        if (t.joinable())
            t.join();
    }

    // draw result
    DrawBuffer(screenBuf, maxX, maxY);

    mvprintw(10, 10, "%.9f", zoom);
}
