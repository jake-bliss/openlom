#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
extern int g_556098;
extern int alpha_ramp_table[256];
struct E1Bp {
    G6Pl *a;
    int x, y, w, h;
    E1Bp() { g_58364c += 0x14; }
    ~E1Bp() { g_58364c -= 0x14; }
};
#define E1M1 (*(unsigned short *)((char *)&g_584ae8 + 0x91a))
#define E1M2W (*(unsigned *)((char *)&g_584ae8 + 0x91c))
#define E1M2 (*(unsigned short *)((char *)&g_584ae8 + 0x91c))
#define E1M3 (*(unsigned short *)((char *)&g_584ae8 + 0x91e))
struct E1Pl : G6Pl {
    void surf_blend(E1Bp *p1, E1Bp *p2, int dx, int dy, int alpha, int pal);
};
void E1Pl::surf_blend(E1Bp *p1, E1Bp *p2, int dx, int dy, int alpha, int pal)
{
    E1Bp s;
    s = *p1;
    E1Bp t;
    t = *p2;
    if (((p1->a->flags ^ p2->a->flags) & 4) != 0) {
        g_584ae8.f5047d0("mixed page types not supported\r\n");
        return;
    }
    if (alpha > 0xff || alpha < 0) {
        g_584ae8.f5047d0("No more than 256 alpha values supported\r\n");
        return;
    }
    if (g_556098 != alpha) {
        for (int i = 1; i < alpha; i++)
            alpha_ramp_table[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5737304 + lom_ix(i) * 4) - 5769048) / 4)] = (i << 16) / alpha;
        g_556098 = alpha;
    }
    if (dx < 0) {
        s.w += dx;
        s.x -= dx;
        t.x -= dx;
        dx = 0;
    }
    if (dy < 0) {
        s.h += dy;
        s.y -= dy;
        t.y -= dy;
        dy = 0;
    }
    if (w <= s.w + dx)
        s.w = w - dx;
    if (h <= s.h + dy)
        s.h = h - dy;
    if ((flags & 4) == 0) {
        if (LOM_X10V(*this) == 0)
            LOM_X10SET(*this, LOM_X10V(*p1->a));
        int dp = pitch;
        unsigned char *d = LOM_I2P(unsigned char *, a0) + dy * dp + dx;
        int sp_ = s.a->pitch;
        unsigned char *sr = LOM_I2P(unsigned char *, s.a->a0) + s.y * sp_ + s.x;
        int tp = t.a->pitch;
        unsigned char *tr = LOM_I2P(unsigned char *, t.a->a0) + t.y * tp + t.x;
        int rows = s.h;
        if (rows - 1 >= 0) {
            do {
                if (s.w - 1 >= 0) {
                    unsigned char *p = sr + s.w - 1;
                    int n = s.w;
                    do {
                        if (p[tr - sr] != 0 && (alpha >> 1) < (int)p[tr - sr])
                            p[d - sr] = *p;
                        p--;
                        n--;
                    } while (n != 0);
                }
                d += dp;
                tr += tp;
                sr += sp_;
                rows--;
            } while (rows != 0);
        }
    } else if ((p1->a->flags & 4) == 0) {
        int dp = pitch >> 1;
        int sp_ = s.a->pitch;
        if ((s.a->flags & 4) != 0)
            sp_ >>= 1;
        int tp = t.a->pitch;
        if ((t.a->flags & 4) != 0)
            tp >>= 1;
        unsigned short *d = LOM_I2P(unsigned short *, a0) + (dp * dy + dx);
        unsigned char *sr = LOM_I2P(unsigned char *, s.a->a0) + sp_ * s.y + s.x;
        unsigned char *tr = LOM_I2P(unsigned char *, t.a->a0) + tp * t.y + t.x;
        unsigned short *pal_ = (unsigned short *)(LOM_X10V(*s.a) + pal * 0x20);
        int rows = s.h;
        if (rows - 1 >= 0) {
            int last = s.w - 1;
            do {
                if (last >= 0) {
                    unsigned char *p = sr + last;
                    unsigned short *q = d + last;
                    int n = s.w;
                    do {
                        unsigned m = p[tr - sr];
                        if (m != 0) {
                            if (m == alpha) {
                                *q = pal_[*p];
                            } else {
                                unsigned short u2 = *q;
                                unsigned short u3 = pal_[*p];
                                int c4 = alpha_ramp_table[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5737304 + lom_ix(m) * 4) - 5769048) / 4)];
                                int c5 = alpha_ramp_table[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5737304 + lom_ix(15 - m) * 4) - 5769048) / 4)];
                                *q = ((unsigned short)(((unsigned)(u2 & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) * c5 + (unsigned)(u3 & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) * c4) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) +
                                     ((unsigned short)((((*(unsigned *)((char *)&g_584ae8 + (2588))) & 0xffff & (unsigned)u2) * c5 + ((*(unsigned *)((char *)&g_584ae8 + (2588))) & 0xffff & (unsigned)u3) * c4) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2588)))) +
                                     ((unsigned short)(((unsigned)((*(unsigned short *)((char *)&g_584ae8 + (2590))) & u2) * c5 + (unsigned)((*(unsigned short *)((char *)&g_584ae8 + (2590))) & u3) * c4) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2590))));
                            }
                        }
                        p--;
                        q--;
                        n--;
                    } while (n != 0);
                }
                tr += tp;
                d += dp;
                sr += sp_;
                rows--;
            } while (rows != 0);
        }
    } else {
        int dp = pitch >> 1;
        int sp_ = s.a->pitch;
        if ((s.a->flags & 4) != 0)
            sp_ >>= 1;
        int tp = t.a->pitch;
        if ((t.a->flags & 4) != 0)
            tp >>= 1;
        unsigned short *d = LOM_I2P(unsigned short *, a0) + (dp * dy + dx);
        unsigned short *sr = LOM_I2P(unsigned short *, s.a->a0) + (sp_ * s.y + s.x);
        unsigned short *tr = LOM_I2P(unsigned short *, t.a->a0) + (tp * t.y + t.x);
        int rows = s.h;
        if (rows - 1 >= 0) {
            do {
                if (s.w - 1 >= 0) {
                    unsigned short *q = d + (s.w - 1);
                    int n = s.w;
                    do {
                        unsigned short *p = (unsigned short *)((char *)sr - (char *)d + (char *)q);
                        unsigned m = *(unsigned short *)((char *)p + ((char *)tr - (char *)sr));
                        if (m != 0) {
                            if (m == alpha) {
                                *q = *p;
                            } else {
                                unsigned short u2 = *p;
                                unsigned short u3 = *q;
                                int c4 = alpha_ramp_table[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5737304 + lom_ix(m) * 4) - 5769048) / 4)];
                                int c5 = alpha_ramp_table[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5737304 + lom_ix(15 - m) * 4) - 5769048) / 4)];
                                *q = ((unsigned short)(((unsigned)(u2 & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) * c4 + (unsigned)(u3 & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) * c5) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2586)))) +
                                     ((unsigned short)((((*(unsigned *)((char *)&g_584ae8 + (2588))) & 0xffff & (unsigned)u2) * c4 + ((*(unsigned *)((char *)&g_584ae8 + (2588))) & 0xffff & (unsigned)u3) * c5) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2588)))) +
                                     ((unsigned short)(((unsigned)((*(unsigned short *)((char *)&g_584ae8 + (2590))) & u2) * c4 + (unsigned)((*(unsigned short *)((char *)&g_584ae8 + (2590))) & u3) * c5) >> 16) & (*(unsigned short *)((char *)&g_584ae8 + (2590))));
                            }
                        }
                        q--;
                        n--;
                    } while (n != 0);
                }
                d += dp;
                sr += sp_;
                tr += tp;
                rows--;
            } while (rows != 0);
        }
    }
}
