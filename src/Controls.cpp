#include <ncurses.h>
#include <functional>
#include <stdlib.h>

static std::array<std::function<void()>, 512> bindFunctions;

double posX = 0; double posY = 0;
double zoom = 1;

void MoveUp() {
    posY += 0.1 / zoom;
}

void MoveDown() {
    posY -= 0.1 / zoom;
}

void MoveLeft() {
    posX += 0.1 / zoom;
}

void MoveRight() {
    posX -= 0.1 / zoom;
}

void ZoomIn() {
    zoom *= 0.9;
}

void ZoomOut() {
    zoom /= 0.9;
}

void InitBinds() {
    bindFunctions[KEY_UP] = MoveUp;
    bindFunctions[KEY_DOWN] = MoveDown;
    bindFunctions[KEY_RIGHT] = MoveRight;
    bindFunctions[KEY_LEFT] = MoveLeft;

    bindFunctions['i'] = ZoomIn;
    bindFunctions['o'] = ZoomOut;
}

void HandleInput() {
    int ip = getch();
    if (ip == ERR) return;

    if (ip >= 0 && ip < 512 && bindFunctions[ip] != NULL) {
        bindFunctions[ip]();
    }
}
