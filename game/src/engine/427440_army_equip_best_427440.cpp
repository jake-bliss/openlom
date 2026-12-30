#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
static inline G1CDefT *g1c_def(int d)
{
    if (d >= 0 && d < g_5cd2f0 && g_5cd2f4 != 0)
        return &g_5cd2f4[d];
    return 0;
}
int G1CArmyS::f427440(int def)
{
    G1CDefT *d = g1c_def(def);
    if (d == 0 || d->f164 != 0x24 || d->f1c != 1)
        return 0;
    int best = -1, top = 0;
    for (int i = 0; i < unit_count; i++) {
        G1CSlotS *s = (G1CSlotS *)&slots[i];
        G1CDefT *e = g1c_def(s->w[0]);
        if (e != 0 && e->f164 == 3 && e->f1c == 1) {
            if (best == -1) {
                best = i;
                top = s->w[(6)] >> 8;
            } else if ((s->w[(6)] >> 8) > top) {
                best = i;
                top = s->w[(6)] >> 8;
            }
        }
    }
    if (best < 0 || best >= unit_count)
        return 0;
    G1CSlotS *s = (G1CSlotS *)&slots[best];
    if (!s->unit_permanent_polymorph(def))
        return 0;
    d = g1c_def(def);
    if (d != 0 && d->f164 == 0x24 && d->f1c == 1) {
        G1CLinkT *l = s->f529140();
        if (l != 0)
            lom_cst(8, &(l->f10),  (0));
    }
    game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    return 1;
}
