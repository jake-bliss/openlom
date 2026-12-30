#define LOM_VIEW_g6imp_18 const char * ) d + 0x28
#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define LOM_DSCSURF(d) g6_dsc_surf(d)
#else
#define LOM_DSCSURF(d) (*(void **)((char *)(d) + 0x24))
#endif
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6BM(hd) (((G6ImpEnt *)(hd))->bm)
#else
#define G6BM(hd) ((hd)->bm)
#endif
#include "../../include/lom/lp64.h"
G6Dds *G6Sw::imp_player_get_surface()
{
    if (sk.src == 0)
        return 0;
    if (sk.src->h == 0)
        return 0;
    if (a24 == 0)
        return 0;
    G6Bm *bm = G6BM(sk.src->h);
    if (bm == 0)
        return 0;
    G6Dds *s;
    if (bm->fl & 0x33) {
        s = sk.surf;
        if (s) {
            lom_iptr v = LOM_P2I(a1c->sf);
            if (sk.a8 == v)
                return s;
            sk.a8 = v;
        } else {
            s = g_585178;
        }
        G6Dsc d;
        memset(&d, 0, sizeof(d));
        d.sz = 0x6c;
        s->Lock(0, &d, 1, 0);
        f4f46f0(sk.src->h, a1c, LOM_DSCSURF(&d), 0, a28 & 1);
        if (a28 & 1) {
            G6Fr *f = a1c;
            unsigned char *p = (unsigned char *)LOM_DSCSURF(&d);
            int w = f->w;
            int h = f->h;
            if (w > 0 && h > 0) {
                int m = w - 1;
                int half = (m >> 1) - 1;
                if (half) {
                    do {
                        unsigned char *a = p + half;
                        unsigned char *b = p + m - half;
                        int i = LOM_PD32(a, p);
                        do {
                            unsigned char t = *b;
                            unsigned char u = *a;
                            *a = t;
                            a--;
                            i--;
                            *b = u;
                            b++;
                        } while (i >= 0);
                        p += w;
                        h--;
                    } while (h);
                }
            }
        }
        s->Unlock(0);
        return s;
    }
    if (a28 & 1) {
        G6Fx fx;
        fx.fx |= 2;
        fx.sz = 0x64;
        s = g_585178;
        g_585178->Blt(0, a1c->sf, 0, 0x1008800, &fx);
        g_583724 = 0;
        g_583728 = 0;
        return s;
    }
    return a1c->sf;
}
