#pragma once

#include "rect4.h"

struct G6Imp {
    int graphic_bounds(Rect4 *, int, int) __asm__("__ZN5G6Imp14graphic_boundsEP6G5Rectii");
    void graphic_draw(void *, int, int, int, int) __asm__("__ZN5G6Imp12graphic_drawEP4G6Pliiii");
};
