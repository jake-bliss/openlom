#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl isplayerinsidecity_q(GameScript *vm)
{
    ScriptValue v;
    W4B1_POPR(vm, v);
    int fx;
    float f;
    int id;
    if (!script_value_decode(&v, &id, &fx, &f)) {
        w4b1_raise(vm, 0xe);
        W4B1_PUSH_RET(vm, 0, full);
    }
    {
        int hi = map_entity_high_index;
        for (int i = g_5ae998; i <= hi; i++) {
            char *e = ((W4b1_4f6000 *)map_entity_table)->f4f6000(i);
            if (e != 0 && *(int *)(e + (8)) == 0 && *(int *)(e + (144)) == id && !((B407d50 *)e)->f407d50()) {
                unsigned fl;
                ((W4b1_4a9a60 *)g_5ae958)->f4a9a60(&fl, *(int *)(e + (56)));
                if (fl & 0x1000)
                    W4B1_PUSH_RET(vm, -1, full);
            }
        }
        W4B1_PUSH_RET(vm, 0, full);
    }
full:
    w4b1_raise(vm, 3);
}
