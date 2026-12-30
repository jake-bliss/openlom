#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct D2Zh : G12Bt {
    void sq_add_all(unsigned mask);
};
extern unsigned select_army_proc;
extern int *select_army_proc_payload;
void D2Zh::sq_add_all(unsigned mask)
{
    G12Un48 *u;
    selection_clear();
    for (u = (G12Un48 *)map_entity_table.f4fbe60(0, 0); u != 0; u = (G12Un48 *)map_entity_table.f4fbe60((G12Army *)u, 0)) {
        if (u->f407d50() == 0 && u->f48 == owner && (mask & (1 << u->f5ac)) != 0)
            ((G12Z7 *)this)->sel_add_army(u);
    }
    ((G12Vm *)game_script_vm)->f4d05e0(select_army_proc, select_army_proc_payload);
}
