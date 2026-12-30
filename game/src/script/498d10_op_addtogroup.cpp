#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_addtogroup(GameScript *vm)
{
    int v, id;
    {
        ScriptValue t;
        W4B2_POP(vm, t, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&t, &v, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue t;
        W4B2_POP(vm, t, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&t, &id, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    char *e = ((B482ac0 *)g_5aa12c)->f482ac0(id, 0);
    if (e == 0) {
        vm->set_error_message(msg_no_army);
        return;
    }
    int o = *(int *)(e + (144));
    EngPlayerRec *p = (o >= 0 && o < 16) ? &g_players[o] : 0;
    if (p != 0) {
        W4b2Group *g = (W4b2Group *)(p->b + (5928));
        if (g != 0) {
            g->lst_remove_member(e);
            g->lst_add_to_group(e, v);
        }
    }
}
