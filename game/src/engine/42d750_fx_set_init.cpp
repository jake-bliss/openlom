#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
void G1DImp::fx_set_init(int id, int a, int t)
{
    lom_cst(8, &(w8),  (id));
    G1DDef *d = g_5cd334.aura_type_table_get(id);
    if (id == -1)
        fx_set_stop_sound();
    if (d == 0) {
        fx_set_free();
        return;
    }
    unsigned v = ((G1DSp *)d)->w8;
    lom_cst(8, &(w0),  (a));
    lom_cst(8, &(w4),  (v));
    f42d570(&o10, d->f42dcf0());
    f42d570(&o14, d->f42dd70());
    f42d570(&o18, d->f42ddf0());
    f42d570(&o1c, d->f42de70());
    if (t > -1)
        fx_play_start_sound(t);
}
