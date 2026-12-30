#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Bt::sel_select_terrain_sprite(int id)
{
    G12Un48 *u = (G12Un48 *)((G12Cb *)&g_5aa12c)->f482ac0(id, 1);
    int v;
    if (u == 0)
        return 0;
    selection_clear();
    u->f30 |= 2;
    if (lom_cld(8, &(u->f58)) != 0)
        ((G12Un48 *)lom_cld(8, &(u->f58)))->f30 |= 0x20;
    v = lom_cld(8, &(u->f1c));
    ((int *)this)[6] = id;
    ((int *)this)[5] = v;
    ((G12Vm *)game_script_vm)->f4d05e0(script_select_tsprite_proc, script_select_tsprite_proc_value);
    return 1;
}
