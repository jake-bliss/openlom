#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
int G5Win::dialog_bounds_at(G5Rect *out, int a, int b)
{
    int sx = (((lom_win *)(this))->f3c);
    int sy = (((lom_win *)(this))->f40);
    (((lom_win *)(this))->f3c) = a;
    (((lom_win *)(this))->f40) = b;
    G5Rect lr;
    G5Rect *r = this->dialog_bounds(&lr);
    out->l = r->l;
    out->t = r->t;
    out->r = r->r;
    out->b = r->b;
    (((lom_win *)(this))->f40) = sy;
    (((lom_win *)(this))->f3c) = sx;
    return 1;
}
