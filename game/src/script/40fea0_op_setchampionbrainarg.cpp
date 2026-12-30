#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setchampionbrainarg(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int idx; int  val;
        float fl;
        int ix;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    f.v = ((W2d1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.val, &f.ix, &f.fl)) {
        g->throw_error(0xe);
        return;
    }
    f.v = ((W2d1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.idx, (int *)&f.fl, (float *)&f.ix)) {
        g->throw_error(0xe);
        return;
    }
    f.v = ((W2d1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.fl, (float *)&f.ix)) {
        g->throw_error(0xe);
        return;
    }
    int id = LOM_SLOT(vm);
    lom_iptr o = LOM_P2I(((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id));
    if (o == 0) {
        g->set_error_message(g_5557ac);
        VM_PUSH_LOCALVAL(g, 1, 0);
        return;
    }
    if (f.idx >= 0 && f.idx < *(int *)(o + LOM_SZ(0x44, 0x50))) {
        *(int *)(o + (*(int *)(o + LOM_SZ(0x44, 0x50)) - f.idx) * 4 + LOM_SZ(0x18, 0x24)) = f.val;
        return;
    }
    g->set_error_message(g_5557a0);
    VM_PUSH_LOCALVAL(g, 1, 0);
}
