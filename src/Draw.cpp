#include <ncurses.h>
#include <limits.h>
#include "Classes/Complex.hpp"
#include "Controls.hpp"

bool IsInside(Complex c) {
    if (c.Magnitude() > 2.0) return false;
    
    int iter = 1000+zoom;
    
    // brent's cycle algorithm: https://en.wikipedia.org/wiki/Cycle_detection#Brent's_algorithm
    int power = 1; int lam = 1;
    Complex tortoise = c; // z_0
    Complex hare = c * c + c; // z_1

    for (int i = 0; i < iter; i++) {
        if (power == lam) {
            tortoise = hare;
            power *= 2;
            lam = 0;
        }

        hare *= hare; hare += c; // z_n+1 = z_n^2 + c
        lam++;

        if (tortoise == hare) return true;
        if (hare.real * hare.real + hare.imag * hare.imag > 4.0)
            return false;
    }
    
    return true;
}

void DrawMandelbrot() {
    int maxX = 0, maxY = 0;
    getmaxyx(stdscr, maxY, maxX);

    //double delta = zoom/100;
    //double screenRatio = 30/zoom;
    mvprintw(10, 10, "%.9f", zoom);
    for (int screenX = 0; screenX < maxX; screenX++) {
        for (int screenY = 0; screenY < maxY; screenY++) {
            double real = (screenX - maxX/2.0) / maxX * 4.0 / zoom + posX;
            double imag = (screenY - maxY/2.0) / maxY * 4.0 / zoom + posY;
            
            Complex c = {real, imag};
            if (!IsInside(c)) continue;

            mvaddch(screenY, screenX, '+');
        }
    }
}
