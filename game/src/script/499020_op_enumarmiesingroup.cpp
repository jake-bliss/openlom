#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumarmiesingroup(GameScript *vm)
{
    ScriptValue p = vm->pop_inline();
    ScriptValue v = vm->pop_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    EngPlayerRec *pl = (g_combat_none >= 0 && g_combat_none < 16) ? &g_players[g_combat_none] : 0;
    if (pl == 0) {
        vm->set_error_message(msg_no_player);
        return;
    }
    char *grp = (char *)pl + (5928);
    if (grp != 0)
        ((B498770 *)grp)->lst_enum_group_armies(id, p.tag, LOM_SVV(p), vm);
}
