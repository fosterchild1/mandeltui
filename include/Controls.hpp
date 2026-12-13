#pragma once

#include <gmpxx.h>

extern mpf_class posX; extern mpf_class posY;
extern mpf_class zoom;

void InitControlKeybinds();

void HandleInput(int ip);
