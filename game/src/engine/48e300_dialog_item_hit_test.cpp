#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
extern char imp_table[];
#ifdef __LP64__
extern "C" int lom_pl4_hit(const void *, int, int);
#endif
unsigned G5Win::dialog_item_hit_test(unsigned a, int b, int c, int d)
{
    G5ImpQ *o = ((G5ImpY *)&imp_table)->graphic_slot_at((int)(((lom_win *)(this))->f0c[0].f0));
    if (o == 0) {
        G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0((((lom_win *)(this))->f0c[0].f0));
        if (w != 0)
            return w->dialog_contains_point(a, b, c, d);
    } else {
        G5Rect r;
        if (o->graphic_bounds(&r, c + *(int *)this, *(int *)((char *)this + (8)) + d) == 0)
            return 0;
        if (PtInRect(&r, a, b) != 0) {
#ifdef __LP64__
            void *p = (void *)((G5ImpY *)&imp_table)->graphic_get_doodad((int)(((lom_win *)(this))->f0c[0].f0));
            if (p == 0)
                return 1;
            return lom_pl4_hit(p, a - c, b - d);
#else
            int *p = ((G5ImpY *)&imp_table)->graphic_get_doodad((int)(((lom_win *)(this))->f0c[0].f0));
            if (p == 0)
                return 1;
            int *s = (int *)*p;
            int dy = b - d;
            int dx = a - c;
            if ((*(unsigned char *)(s + 5) & 4) == 0) {
                if (-1 < dx && -1 < dy && dx < p[3] && dy < p[4])
                    return *(char *)((p[2] + dy) * s[3] + p[1] + dx + *s) != 0;
            } else if (-1 < dx && -1 < dy && dx < p[3] && dy < p[4]) {
                return *(short *)(*s + ((p[2] + dy) * (s[3] >> 1) + p[1] + dx) * 2) != 0;
            }
            return 1;
#endif
        }
    }
    return 0;
}
#else
extern char imp_table[];
unsigned G5Win::dialog_item_hit_test(unsigned a, int b, int c, int d)
{
    G5ImpQ *o = ((G5ImpY *)&imp_table)->graphic_slot_at(*(int *)((char *)this + 0xc));
    if (o == 0) {
        G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0(*(unsigned *)((char *)this + 0xc));
        if (w != 0)
            return w->dialog_contains_point(a, b, c, d);
    } else {
        G5Rect r;
        if (o->graphic_bounds(&r, c + *(int *)this, *(int *)((char *)this + 4) + d) == 0)
            return 0;
        if (PtInRect(&r, a, b) != 0) {
            int *p = ((G5ImpY *)&imp_table)->graphic_get_doodad(*(int *)((char *)this + 0xc));
            if (p == 0)
                return 1;
            int *s = (int *)*p;
            int dy = b - d;
            int dx = a - c;
            if ((*(unsigned char *)(s + 5) & 4) == 0) {
                if (-1 < dx && -1 < dy && dx < p[3] && dy < p[4])
                    return *(char *)((p[2] + dy) * s[3] + p[1] + dx + *s) != 0;
            } else if (-1 < dx && -1 < dy && dx < p[3] && dy < p[4]) {
                return *(short *)(*s + ((p[2] + dy) * (s[3] >> 1) + p[1] + dx) * 2) != 0;
            }
            return 1;
        }
    }
    return 0;
}
#endif
