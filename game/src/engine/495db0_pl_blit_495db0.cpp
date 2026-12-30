#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
struct E2Sp {
    G6Pl *a;
    int x, y, w, h;
    E2Sp(const E2Sp &s)
    {
        g_58364c += 0x14;
        *this = s;
    }
    ~E2Sp() { g_58364c -= 0x14; }
};
struct E2Pl3 : G6Pl {
    void pl_blit(E2Sp *sp, int dx, int dy);
    void f438950(E2Sp *s, int dx, int dy) __asm__("__ZN7G2cPage14gfx_blit_pal16EP7G2cBlitii");
};
void E2Pl3::pl_blit(E2Sp *sp, int dx, int dy)
{
    E2Sp s(*sp);
    if (dx < 0) {
        s.w += dx;
        s.x -= dx;
        dx = 0;
    }
    if (dy < 0) {
        s.h += dy;
        s.y -= dy;
        dy = 0;
    }
    if (s.w + dx >= w)
        s.w = w - dx;
    if (s.h + dy >= h)
        s.h = h - dy;
    if (flags & 4) {
        if (sp->a->flags & 4) {
            int dp = pitch >> 1;
            int spp = s.a->pitch;
            if (s.a->flags & 4)
                spp >>= 1;
            short *d = LOM_I2P(short *, a0) + (dp * dy + dx);
            short *sr = LOM_I2P(short *, s.a->a0) + (spp * s.y + s.x);
            int rows = s.h;
            if (rows - 1 >= 0) {
                do {
                    memcpy(d, sr, s.w * 2);
                    d += dp;
                    sr += spp;
                    rows--;
                } while (rows != 0);
            }
        } else {
            f438950(&s, dx, dy);
        }
    } else {
        if (LOM_X10V(*this) == 0)
            LOM_X10SET(*this, LOM_X10V(*sp->a));
        int dp = pitch;
        char *d = LOM_I2P(char *, a0) + dy * dp + dx;
        int spp = s.a->pitch;
        char *sr = LOM_I2P(char *, s.a->a0) + s.y * spp + s.x;
        int rows = s.h;
        if (rows - 1 >= 0) {
            do {
                memcpy(d, sr, s.w);
                d += dp;
                sr += spp;
                rows--;
            } while (rows != 0);
        }
    }
}
