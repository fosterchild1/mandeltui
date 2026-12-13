#include <ncurses.h>
#include <locale.h>
#include "Controls.hpp"
#include "Draw.hpp"
#include <gmpxx.h>

void InitNcurses() {
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    initscr();
    cbreak(); 
    curs_set(0);

	if (has_colors()) {
        start_color();
        use_default_colors();
    }

    //nodelay(stdscr, TRUE); the set should not be rerendered if no controls got changed
    keypad(stdscr, TRUE);
}

int main() {
	mpf_set_default_prec(256); // 256bit precision for mpf_t
	// TODO: set default precision dynamically, higher levels dont need 256 bit precision

    InitNcurses();
    InitControlKeybinds();

    while (true || napms(10)) {
		erase();

        DrawMandelbrot();
        HandleInput(getch());
    }
    endwin();
    return 0;
}
