#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DSp::aura_type_load_image(int *pid, int *pstate, unsigned a, int *b, int st)
{
    void *r;
    G1DImpObj *o;
    if (*pid < 0) {
        r = f4b0b80(a, b, st);
        if (r == 0)
            return -1;
        G1DArgs args(g_555e48);
        *pid = imp_table.graphic_new_imp(LOM_P2I(r), &args);
        *pstate = st;
        o = imp_table.graphic_get_imp(*pid);
        if (o != 0) {
            o->f49ab90(1);
            return *pid;
        }
    } else {
        if (*pstate == st)
            return *pid;
        r = f4b0b80(a, b, st);
        if (r == 0)
            return -1;
        o = imp_table.graphic_get_imp(*pid);
        if (o == 0)
            return -1;
        if (o->f49b450(r, 0) == 0)
            return -1;
        *pstate = st;
        ((G1DAS *)&g_584ae8)->f4f6670(o);
    }
    return *pid;
}
