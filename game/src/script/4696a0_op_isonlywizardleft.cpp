#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_isonlywizardleft(GameScript *vm)
{
    EntityTable *t = (EntityTable *)map_entity_table;
    int hi = t->max_used;
    int n = 0;
    for (int i = t->first_dynamic; i <= hi; i++) {
        Entity *e = t->get(i);
        if (e != 0 && *(int *)((char *)e + (8)) == 0 && !((W4a1B421840 *)e)->f407d50() &&
            !((E7Army *)e)->f420620() && *(int *)((char *)e + (144)) == g_5577c8 &&
            !((W4a1B525fc0 *)((char *)e + (384)))->f525fc0())
            n++;
    }
    VM_PUSH_LOCALVAL(vm, 1, n);
}
