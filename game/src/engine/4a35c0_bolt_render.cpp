#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,76,80};
static const int lom_cs0[] = {0,4,8};
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/types/sound_manager.h"
#ifdef __LP64__
extern int g_lom_bolt_xstep;
extern int g_lom_bolt_ystep;
#endif
void G7El::bolt_render()
{
#ifdef __LP64__
    g_lom_bolt_xstep = 0;
    g_lom_bolt_ystep = 0;
#endif
    G7Ey *a = (G7Ey *)g_state.find(w4, 0);
    G7Ey *b = (G7Ey *)g_state.find(wc, 0);
    if (a == 0 || b == 0 || a->q2c == 0)
        return;
    if (a->loc != b->loc && a->f44 != ((G7Map *)&g_state.map)->f4a8b50(a->loc, b->loc))
        return;
    int x1, y1, x2, y2;
    for (int k = 0; k < 4; k++) {
        if (b3c[(lom_cm(lom_cv0, lom_cs0, 3, 60 + lom_ix(k)) - 60)] < 0 && 0 < k)
            return;
        if (a->q2c->f49cb20(&x1, &y1, (int)b3c[(lom_cm(lom_cv0, lom_cs0, 3, 60 + lom_ix(k)) - 60)], -1) == 0) {
            if (b3c[(lom_cm(lom_cv0, lom_cs0, 3, 60 + lom_ix(k)) - 60)] >= 0)
                continue;
            x1 = lom_cld(8, &(a->x));
            y1 = lom_cld(8, &(a->y));
        } else {
            x1 += a->x;
            y1 += a->y;
        }
        if (b->q2c->f49cb20(&x2, &y2, (int)b40[(lom_cm(lom_cv0, lom_cs0, 3, 64 + lom_ix(k)) - 64)], -1) == 0) {
            x2 = lom_cld(8, &(b->x));
            y2 = lom_cld(8, &(b->y));
        } else {
            x2 += b->x;
            y2 += b->y;
        }
        int mx = ((x2 - x1) >> 1) + x1;
        int my = ((y2 - y1) >> 1) + y1;
        if (w54 < 1000) {
            mx = mx - 0x28 + (int)(f53a110() * 0x50) / 0x8000;
            my = my - 0x28 + (int)(f53a110() * 0x50) / 0x8000;
        }
        if ((w0 & 1) == 0) {
            if (w50 >= 0) {
                SoundManager *n = (SoundManager *)&g_585408;
                n->f13a8 = 0;
                n->f13a0 = n->f136c;
                n->f139c = w50;
                n->f1398 = -1000;
                n->f13ac = 0;
                n->f478c00(w50);
            }
            b->f41dbd0(w1c, 0, (int)b40[(lom_cm(lom_cv0, lom_cs0, 3, 64 + lom_ix(k)) - 64)]);
            b->f41efa0(w18);
            w0 |= 1;
        }
        for (int i = 0; i < n38; i++) {
            bolt_draw_jagged(x1, y1, mx, my);
            bolt_draw_jagged(mx, my, x2, y2);
        }
    }
}
