#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumhistoricevents(GameScript *vm)
{
    ScriptValue p = vm->pop_inline();
    ScriptValue v = vm->pop_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    if (W2d1ClrErr(vm)) {
        vm->set_error_message(g_55d814);
        return;
    }
    EngPlayerRec *pl = (id >= 0 && id < 16) ? &g_players[id] : 0;
    if (pl == 0) {
        vm->set_error_message(g_55d814);
        return;
    }
    ((B4bc970 *)pl)->player_enum_historic_events(vm, p.tag, LOM_SVV(p));
}
