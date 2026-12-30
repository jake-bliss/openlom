#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getchampionbrainarg(GameScript *vm)
{
    int id;
    struct { int idx; float fl; int ix; ScriptValue v; } T;
    T.v = ((W2d1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v, &T.idx, &T.ix, &T.fl)) {
        vm->throw_error(0xe);
        return;
    }
    T.v = ((W2d1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v, &id, (int *)&T.fl, (float *)&T.ix)) {
        vm->throw_error(0xe);
        return;
    }
    lom_iptr o = LOM_P2I(((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id));
    if (o == 0) {
        vm->set_error_message(g_5557ac);
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    if (T.idx >= 0 && T.idx < *(int *)(o + LOM_SZ(0x44, 0x50))) {
        VM_PUSH_LOCALVAL(vm, 1, *(int *)(o + (*(int *)(o + LOM_SZ(0x44, 0x50)) - T.idx) * 4 + LOM_SZ(0x18, 0x24)));
        return;
    }
    vm->set_error_message(g_5557a0);
    VM_PUSH_LOCALVAL(vm, 1, 0);
}
