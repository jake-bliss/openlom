#include "../../include/lom/unit.h"
#include "../../include/lom/types/surf_rec.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
#ifdef __LP64__
typedef SurfRec LomSurf48dab0;
#endif
void *G5Ui::dialog_find_widget_at(int x, int y, int *out, lom_iptr z)
{
    G5Ui *t = this;
    for (;;) {
        int k = 0;
        if (0 < (((lom_win *)(t))->f50)) {
            int o = 0;
            do {
                G5Spr *sp = (G5Spr *)((G5ImpY *)&imp_table)->graphic_get_container(LOM_UR_ID((((lom_win *)(t))->f4c) + o));
                int v;
                if (sp != 0 && (v = sp->f46cab0(z, x, y), v != -1)) {
                    *out = v;
                    return sp;
                }
                G5Ui *u = (G5Ui *)((G5ResY *)&g_res)->f5005f0(LOM_UR_ID((((lom_win *)(t))->f4c) + o));
                if (u != 0) {
                    void *r = u->dialog_find_widget_at(x, y, out, z);
                    if (r != 0)
                        return r;
                }
                k = k + 1;
                o = o + LOM_URSZ;
            } while (k < (((lom_win *)(t))->f50));
        }
        int *p4 = t->dialog_background_image();
        if (p4 != 0) {
            int *s = (int *)lom_cld(8, &(*p4));
            int dy = y - (((lom_win *)(t))->f40);
            int dx = x - (((lom_win *)(t))->f3c);
            unsigned c;
#ifdef __LP64__
            LomSurf48dab0 *sf = (LomSurf48dab0 *)s;
            if ((sf->f14 & 4) == 0) {
#else
            if ((*(unsigned char *)(s + 5) & 4) == 0) {
#endif
                if (dx < 0 || dy < 0 || p4[(4)] <= dx || p4[(5)] <= dy)
                    goto neg;
#ifdef __LP64__
                c = *(unsigned char *)((p4[(3)] + dy) * sf->f0c + p4[(2)] + dx + sf->f00);
#else
                c = *(unsigned char *)((p4[2] + dy) * s[3] + p4[1] + dx + *s);
#endif
            } else if (dx < 0 || dy < 0 || p4[(4)] <= dx || p4[(5)] <= dy) {
            neg:
                c = 0xffffffff;
            } else {
#ifdef __LP64__
                c = *(unsigned short *)(sf->f00 + ((p4[(3)] + dy) * (sf->f0c >> 1) + p4[(2)] + dx) * 2);
#else
                c = *(unsigned short *)(*s + ((p4[2] + dy) * (s[3] >> 1) + p4[1] + dx) * 2);
#endif
            }
            if (0 < (int)c)
                return 0;
        }
        if ((*(unsigned char *)&(((lom_win *)(t))->f04) & 4) == 0)
            return 0;
        t = (G5Ui *)(((lom_win *)(t))->f00);
        if (t == 0)
            return 0;
    }
}
