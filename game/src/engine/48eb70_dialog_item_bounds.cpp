#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char imp_table[];
G5Rect *G5Win::dialog_item_bounds(G5Rect *out)
{
    G5Rect r;
    r.b = -1;
    r.r = -1;
    r.l = 0x280;
    r.t = 0x1e0;
    G5ImpQ *o = ((G5ImpY *)&imp_table)->graphic_slot_at((int)(((lom_win *)(this))->f0c[0].f0));
    if (o == 0) {
        G5Win *w = (G5Win *)((G5ResY *)&g_res)->f5005f0((((lom_win *)(this))->f0c[0].f0));
        if (w != 0)
            w->dialog_bounds_at(&r, (((lom_win *)(LOM_UR_OWN(this)))->f3c) + *(int *)this, *(int *)((char *)this + ( 8 )) + (((lom_win *)(LOM_UR_OWN(this)))->f40));
    } else {
        o->graphic_bounds(&r, (((lom_win *)(LOM_UR_OWN(this)))->f3c) + *(int *)this, (((lom_win *)(LOM_UR_OWN(this)))->f40) + *(int *)((char *)this + ( 8 )));
    }
    out->l = r.l;
    out->t = r.t;
    out->r = r.r;
    out->b = r.b;
    return out;
}
