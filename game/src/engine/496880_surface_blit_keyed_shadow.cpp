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
struct D4Pl6 : G6Pl {
    void surface_blit_keyed_shadow(D4Sp *sp, int dx, int dy, unsigned char key, unsigned char key2);
};
void D4Pl6::surface_blit_keyed_shadow(D4Sp *sp, int dx, int dy, unsigned char key, unsigned char key2)
{
#ifdef __LP64__
    { volatile unsigned char keyv = key; key = keyv; }
    { volatile unsigned char key2v = key2; key2 = key2v; }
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
    LOM_CNT(15);
    LOM_CNTN(21, (long)s.w * s.h);
    if ((flags & 4) != 0) {
        int mask = ~g_res.rgb_to_pixel16(0x80, 0x80, 0x80);
        if ((sp->a->flags & 4) != 0) {
            int dp = pitch;
            if ((flags & 4) != 0) dp >>= 1;
            int spp = s.a->pitch;
            if ((s.a->flags & 4) != 0) spp >>= 1;
            unsigned short *d = LOM_I2P(unsigned short *, a0) + (dp * dy + dx);
            unsigned short *sr = LOM_I2P(unsigned short *, s.a->a0) + (spp * s.y + s.x);
            int rows = s.h;
            if (rows - 1 >= 0) {
                do {
                    if (s.w - 1 >= 0) {
                        int c = s.w - 1;
                        int n = s.w;
                        do {
                            if (sr[c] != key) {
                                unsigned short v = sr[c];
                                if (v == key2)
                                    v = (unsigned short)((unsigned short)(d[c] >> 1) & mask);
                                d[c] = v;
                            }
                            c--;
                            n--;
                        } while (n != 0);
                    }
                    sr += spp;
                    d += dp;
                    rows--;
                } while (rows != 0);
            }
        } else {
            int dp = pitch;
            if ((flags & 4) != 0) dp >>= 1;
            int spp = s.a->pitch;
            if ((s.a->flags & 4) != 0) spp >>= 1;
            if (s.w > 0 && s.h > 0) {
                unsigned short *d = LOM_I2P(unsigned short *, a0) + (dp * dy + dx);
                unsigned char *sr = LOM_I2P(unsigned char *, s.a->a0) + (spp * s.y + s.x);
                unsigned short *pal = (unsigned short *)LOM_X10V(*s.a);
                int rows = s.h;
                do {
                    int c;
                    for (c = 0; c < s.w; c++) {
                        if (sr[c] != key) {
                            unsigned short v;
                            if (sr[c] == key2)
                                v = (unsigned short)((unsigned short)(d[c] >> 1) & mask);
                            else
                                v = pal[sr[c]];
                            d[c] = v;
                        }
                    }
                    sr += spp;
                    d += dp;
                    rows--;
                } while (rows != 0);
            }
        }
    } else {
        if (LOM_X10V(*this) == 0)
            LOM_X10SET(*this, LOM_X10V(*sp->a));
        int dp = pitch;
        unsigned char *d = LOM_I2P(unsigned char *, a0) + dy * dp + dx;
        int spp = s.a->pitch;
        unsigned char *sr = LOM_I2P(unsigned char *, s.a->a0) + s.y * spp + s.x;
        int r = s.h - 1;
        if (r >= 0) {
            do {
                if (s.w - 1 >= 0) {
                    int c = s.w - 1;
                    int n = s.w;
                    do {
                        if (sr[c] != key)
                            d[c] = sr[c];
                        c--;
                        n--;
                    } while (n != 0);
                }
                d += dp;
                sr += spp;
                r--;
            } while (r >= 0);
        }
    }
}
