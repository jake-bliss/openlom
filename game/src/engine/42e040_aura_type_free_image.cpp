#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
void G1DSp::aura_type_free_image(int *pid, unsigned *pst)
{
    G1DImpObj *o = imp_table.graphic_get_imp(*pid);
    if (o != 0) {
        o->imp_free();
        *pst = 0xffffffff;
        ((G1DAS *)&g_584ae8)->f4f6670(o);
    }
}
