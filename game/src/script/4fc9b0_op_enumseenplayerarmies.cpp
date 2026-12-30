#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumseenplayerarmies(GameScript *vm)
{
    EngPlayer *pl_;
    GameScript *g = vm;
    ScriptValue p = ((W2d1VM *)g)->pop_raise_inline();
    if (vmc_41da00(g) == 0) {
        if ((char)p.tag == 6 && !(p.tag & 0x100))
            goto ok;
        g->raise_error(0x12);
    }
    p.tag = 0;
ok:
    EngPlayer *viewer;
    if (!fetch_player(g, &viewer) || !fetch_player(g, &pl_))
        return;
    {
        int seen = *(int *)((char *)pl_ + (5872));
        int owner = *(int *)((char *)viewer + (5872));
        W4b4Army *e = W4B4_ARMIES->f4fbe60(0, 0);
        while (e != 0) {
            W4b4Army *next = W4B4_ARMIES->f4fbe60(e, 0);
            if (e->f5071c0(seen) && e->owner == owner && !e->army_is_prisoner()) {
                VM_PUSH_LOCALVAL(g, 1, e->id);
                g->exec_value(p.tag, LOM_SVV(p));
                int f = g->exit_flag;
                g->exit_flag = g->quit_flag;
                if (f)
                    return;
            }
            e = next;
        }
    }
}
