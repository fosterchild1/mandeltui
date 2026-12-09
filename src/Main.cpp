#include <ncurses.h>
#include <locale.h>
#include "Controls.hpp"
#include "Draw.hpp"

void initcurses() {
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    initscr();
    noecho();
    cbreak(); 
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();
    }

    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
}

int main() {
    initcurses();
    InitBinds();

    while (true) {
        DrawMandelbrot();
        HandleInput();

        napms(10);
        erase();
    }
    endwin();
    return 0;
}
