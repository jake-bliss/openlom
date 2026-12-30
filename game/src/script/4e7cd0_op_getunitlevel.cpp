#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunitlevel(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int id, b;
    float f;
    ScriptValue v = ((W3a4VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &b, &f)) {
        g->throw_error(0xe);
        g->set_error_message(g_572ac0);
        return;
    }
    v = ((W3a4VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &id, &b, &f)) {
        g->throw_error(0xe);
        g->set_error_message(msg_no_army);
        return;
    }
    int idx = LOM_SLOT(vm);
    char *u = (char *)((B485080 *)g_5aa12c)->f485080(id, 0x3f);
    if (u && idx >= 0 && idx < LOM_UCOUNT(u)) {
        if (LOM_UREALID(u) == -1)
            OutputDebugStringA(g_572aa4);
        int r = ((B5228b0 *)(USLOT(u, idx)))->f5228b0(id, idx);
        VM_PUSH_LOCALVAL(g, 1, r);
    } else {
        g->set_error_message(msg_bad_arguments);
    }
}
