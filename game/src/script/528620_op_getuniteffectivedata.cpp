#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getuniteffectivedata(GameScript *vm)
{LOM_UNSHIFTED("src/vm/528620_op_getuniteffectivedata.cpp: view unknown step: V:__Z23op_getuniteffectivedataP10GameScript:u~16:76524@src/vm/528620_op_getuniteffectivedata.cpp + 0x0 as A:__ZN4D2Sx13sl_attr_fixedEiPi:t"); LOM_UNSHIFTED("src/vm/528620_op_getuniteffectivedata.cpp: view unknown step: V:__Z23op_getuniteffectivedataP10GameScript:u~16:76524@src/vm/528620_op_getuniteffectivedata.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t");
    GameScript *g = vm;
    int kind;
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &kind, &f, &fl)) {
            g->throw_error(0xe);
            return;
        }
    }
    EngUnit *u;
    int idx;
    if (!fetch_unit2(g, &u, &idx))
        return;
    int o2, o3;
    if (kind == 0x2f) {
        int o1, sc;
        ((W4c6USlot *)(USLOT(u, idx)))->f522000(&sc, &o1);
        VM_PUSH_LOCALVAL(g, 1, o1);
        return;
    }
    if (((W4c6USlot *)(USLOT(u, idx)))->unit_get_attr_total(kind, &o2)) {
        VM_PUSH_LOCALVAL(g, 1, o2);
        return;
    }
    if (((W4c6USlot *)(USLOT(u, idx)))->f527fa0(kind, &o3)) {
        VM_PUSH_LOCALVAL(g, 2, o3);
        return;
    }
    g->set_error_message(g_556604);
    VM_PUSH_LOCALVAL(g, 1, 0);
}
