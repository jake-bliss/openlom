#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
struct D4Sp {
    G6Pl *a;
    int x, y, w, h;
    D4Sp(const D4Sp &s)
    {
        g_58364c += 0x14;
        *this = s;
    }
    ~D4Sp() { g_58364c -= 0x14; }
};
struct D4Pl2 : G6Pl {
    void surface_blit_keyed(D4Sp *sp, int dx, int dy, unsigned char key);
    void f43aaa0(D4Sp *s, int dx, int dy, unsigned char key) __asm__("__ZN7G2kPage14gfx_blit_key16EP7G2kBlitiih");
};
void D4Pl2::surface_blit_keyed(D4Sp *sp, int dx, int dy, unsigned char key)
{
#ifdef __LP64__
    { volatile unsigned char keyv = key; key = keyv; }
#endif
    D4Sp s(*sp);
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
    if (w <= s.w + dx)
        s.w = w - dx;
    if (h <= s.h + dy)
        s.h = h - dy;
    LOM_CNT(14);
    LOM_CNTN(20, (long)s.w * s.h);
    if ((flags & 4) == 0) {
        if (LOM_X10V(*this) == 0)
            LOM_X10SET(*this, LOM_X10V(*sp->a));
        int dp = pitch;
        unsigned char *d = LOM_I2P(unsigned char *, a0) + dy * dp + dx;
        int sp_ = s.a->pitch;
        unsigned char *sr = LOM_I2P(unsigned char *, s.a->a0) + s.y * sp_ + s.x;
        int rows = s.h;
        if (rows - 1 >= 0) {
            do {
                if (s.w - 1 >= 0) {
                    unsigned char *p = sr + s.w - 1;
                    int n = s.w;
                    do {
                        if (*p != key)
                            p[d - sr] = *p;
                        p--;
                        n--;
                    } while (n != 0);
                }
                d += dp;
                sr += sp_;
                rows--;
            } while (rows != 0);
        }
    } else if ((sp->a->flags & 4) == 0) {
        f43aaa0(&s, dx, dy, key);
    } else {
        int dp = pitch >> 1;
        int spp = s.a->pitch;
        if ((s.a->flags & 4) != 0)
            spp >>= 1;
        unsigned short *d = LOM_I2P(unsigned short *, a0) + (dp * dy + dx);
        unsigned short *sr = LOM_I2P(unsigned short *, s.a->a0) + (spp * s.y + s.x);
        int rows = s.h;
        if (rows - 1 >= 0) {
            do {
                if (s.w - 1 >= 0) {
                    unsigned short *p = sr + (s.w - 1);
                    int n = s.w;
                    do {
                        if (*p != key)
                            *(unsigned short *)((char *)p + ((char *)d - (char *)sr)) = *p;
                        p--;
                        n--;
                    } while (n != 0);
                }
                sr += spp;
                rows--;
                d += dp;
            } while (rows != 0);
        }
    }
}
