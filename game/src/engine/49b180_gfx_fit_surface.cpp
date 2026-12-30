#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
struct G6Sq {
    int sz, fl, h, w;
    int p10[23];
};
int G6Gs::gfx_fit_surface(int idx, int a, int b, int c)
{
    G6Sq d;
    memset(&d, 0, sizeof d);
    d.sz = 0x6c;
    int W, H;
    if (s[idx] != 0) {
        s[idx]->GetSurfaceDesc(&d);
        int w = d.w;
        int h = d.h;
        if (w >= a && h >= b)
            return 1;
        W = w;
        if (W < a)
            W = a;
        H = b;
        if (h >= b)
            H = h;
    } else {
        W = a;
        H = b;
    }
    return display_create_offscreen_surface(idx, W, H, c);
}
