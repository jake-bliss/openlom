#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getartifactdata(GameScript *vm)
{
    struct { EngUnit *u; ScriptValue v; } T;
    int a, b;
    T.v = w4b1_pop(vm);
    if (!vm_conv_int(T.v, &a))
        goto bad;
    T.v = w4b1_pop(vm);
    if (!vm_conv_int(T.v, &b))
        goto bad;
    {
        EngUnit *&u = T.u;
        int idx;
        if (!fetch_unit2(vm, &u, &idx))
            return;
        char *r = ((B428840 *)(USLOT(u, idx)))->art_list_find_by_key(b);
        if (r == 0) {
            vm->set_error_message(g_555de4);
            return;
        }
        ((B428f70 *)r)->f428f70(vm, a);
    }
    return;
bad:
    w4b1_raise(vm, 0xe);
}
