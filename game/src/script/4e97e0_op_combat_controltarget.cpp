#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
void __cdecl op_combat_controltarget(GameScript *vm)
{
    W4b4CEnt *u;
    if (!fetch_unit(vm, (EngUnit **)&u))
        return;
    int last = (*(int *)(map_entity_table + (48)));
    for (int i = (*(int *)(map_entity_table + (72))); i <= last; i++) {
        W4b4CEnt *e = W4B4_CTAB->f4f6000(i);
        if (e == 0 || e->dead != 0 || e->f407d50() != 0)
            continue;
        int d = u->slot0.f5228b0(u->id, 0) - e->slot0.f5228b0(e->id, 0);
        if (d >= 2) {
            int k = *(int *)(e->slot0.f521e00() + (456));
            if ((k >= 6 && k == 9) || k >= 4) {
                VM_PUSH_LOCALVAL(vm, 1, e->id);
                return;
            }
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, -1);
}
