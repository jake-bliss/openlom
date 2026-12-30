#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G2Pool430460 {
    lom_iptr graphic_get_doodad(int id) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi");
};
extern G2Pool430460 imp_table;
extern int g_5789b8;
struct G2Src430460 {
    int a, b, c, d, e, f, g, h, i;
    lom_iptr j;
};
struct G2Rec430460 {
    lom_iptr r0;
    int r4;
    lom_iptr r8, rc;
    int r10, r14, r18, r1c, r20;
    lom_iptr r24;
    G2Rec430460 *ui_rec_init_430460(G2Src430460 *s);
};
G2Rec430460 *G2Rec430460::ui_rec_init_430460(G2Src430460 *s)
{
    g_5789b8 += 0x2c;
    r0 = imp_table.graphic_get_doodad(s->a);
    r8 = imp_table.graphic_get_doodad(s->b);
    rc = imp_table.graphic_get_doodad(s->h);
    r10 = s->c;
    r14 = s->d;
    r18 = s->e;
    r1c = s->f;
    r20 = lom_cld(8, &(s->i));
    r24 = s->j;
    r4 = s->g;
    return this;
}
