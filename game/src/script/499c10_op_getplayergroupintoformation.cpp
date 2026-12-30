#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getplayergroupintoformation(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int c1, c2, c3, c4, c5, c6, c7;
    GameScript *g = vm;
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c1, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c2, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c3, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c4, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c5, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c6, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c7, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, LOM_SLOT_ADDR(vm), (int *)&f1, &f2))
            goto bad;
    }
    {
        int id = LOM_SLOT(vm);
        EngPlayerRec *p = (id >= 0 && id < 16) ? &g_players[id] : 0;
        if (p == 0) {
            g->set_error_message(msg_no_player);
            return;
        }
        char *q = (char *)p + (5928);
        if (q != 0) {
            int x = ((W4c3B4A51C0 *)(g_5aa12c + (29616)))->f4a51c0(c6, c5);
            int y = ((W4c3B4A51C0 *)(g_5aa12c + (29616)))->f4a51c0(c4, c3);
            ((W4c3B498900 *)q)->lst_group_into_formation(c7, x, y, c2, c1);
        }
    }
    return;
bad:
    g->throw_error(0xe);
}
