#include "../../include/lom/unit.h"
static const int lom_cn0[] = {48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,168,176};
#include "../../include/lom/maps/offmap19_2.h"

#include "../../include/lom/maps/offmap3.h"

#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
G9Ib::G9Ib(int *s)
{
    g_584728 += 0x158;
    for (int k = 0; k < 6; k++) {
        b[k] = 0;
        c[k] = 0;
        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(a[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(k) * 4) - 20) / 4)]) - (char *)(a) + 20), &(a[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(k) * 4) - 20) / 4)]),  (100));
    }
    f2c = LOM_P2I(imp_table.graphic_get_doodad(s[0]));
    G9Q4 *q = (G9Q4 *)imp_table.graphic_get_xywh(s[1]);
    if (q) {
        r.a = q->a;
        r.b = q->b;
        r.c = q->c;
        r.d = q->d;
    } else {
        r.d = 0;
        r.c = 0;
        r.b = 0;
        r.a = 0;
    }
    f30 = LOM_P2I(imp_table.graphic_get_doodad(s[2]));
    n = s[3];
    int i = 0;
    if (n + 1 > 0) {
        do {
            b[i] = (lom_iptr)imp_table.graphic_get_doodad(s[((lom_cm(lom_offmap3_v, lom_offmap3_s, 3, 0 + lom_ix(4 + i) * 4) - 0) / 4)]);
            c[i] = (lom_iptr)imp_table.graphic_get_doodad(s[((lom_cm(lom_offmap3_v, lom_offmap3_s, 3, 0 + lom_ix(10 + i) * 4) - 0) / 4)]);
            i++;
        } while (i < n + 1);
    }
    fd4 = s[(20)];
    lom_cst(8, &(f64),  (lom_cld(8, &(s[0x10]))));
#ifdef __LP64__
    *(unsigned long *)&f68 = *(unsigned long *)&s[(18)];
#else
    f68 = s[0x11];
#endif
    fd0 = -1;
    for (int j = 0; j < 6; j++)
        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(a[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(j) * 4) - 20) / 4)]) - (char *)(a) + 20), &(a[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(j) * 4) - 20) / 4)]),  (100));
    f4eb680(0, 0);
}
