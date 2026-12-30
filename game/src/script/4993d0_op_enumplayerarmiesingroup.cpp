#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumplayerarmiesingroup(GameScript *vm)
{
    int id;
    int a;
    int ix;
    float fl;
    ScriptValue p = vm->pop_inline();
    {
        ScriptValue v = ((W2d1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &id, &ix, &fl)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue w = ((W2d1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&w, &a, (int *)&fl, (float *)&ix)) {
            vm->throw_error(0xe);
            return;
        }
    }
    EngPlayerRec *pl = (id >= 0 && id < 16) ? &g_players[id] : 0;
    if (pl == 0) {
        vm->set_error_message(msg_no_player);
        return;
    }
    char *grp = (char *)pl + (5928);
    if (grp != 0)
        ((B498770 *)grp)->lst_enum_group_armies(a, p.tag, LOM_SVV(p), vm);
}
