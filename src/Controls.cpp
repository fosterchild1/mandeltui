#include <ncurses.h>
#include <functional>
#include <stdlib.h>
#include <gmpxx.h>

static constexpr mp_bitcnt_t POS_ACCURACY = 256;
static std::array<std::function<void()>, 512> bindFunctions;

mpf_class posX(0, POS_ACCURACY); mpf_class posY(0, POS_ACCURACY);
mpf_class zoom(1, POS_ACCURACY);

void MoveUp() {
    posY += 1 / zoom / 10;
}

void MoveDown() {
    posY -= 0.1 / zoom;
}

void MoveLeft() {
    posX -= 0.1 / zoom;
}

void MoveRight() {
    posX += 0.1 / zoom;
}

void ZoomIn() {
    zoom *= 0.9;
}

void ZoomOut() {
    zoom /= 0.9;
}

void InitControlKeybinds() {
    bindFunctions[KEY_UP] = MoveUp;
    bindFunctions[KEY_DOWN] = MoveDown;
    bindFunctions[KEY_RIGHT] = MoveRight;
    bindFunctions[KEY_LEFT] = MoveLeft;

    bindFunctions['i'] = ZoomIn;
    bindFunctions['o'] = ZoomOut;
}

void HandleInput(int ip) {
    if (ip >= 0 && ip < 512 && bindFunctions[ip] != NULL) {
        bindFunctions[ip]();
    }
}
