#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/lp64.h"
extern char spell_table[];
void __cdecl op_enumpossibleresearchtopics(GameScript *vm)
{
    EngPlayer *pl_;
    GameScript *g = vm;
    ScriptValue v;
    ScriptValue w;
    int slot[4];
    {
        GameScript *h = g;
        W4C2_POPV(h, v, w);
    }
    if ((char)v.tag == 0)
        return;
    int id, fx;
    float ff;
    {
        W4C2_POPV(g, w, w);
        if (!script_value_decode(&w, &id, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    if (!fetch_player(g, &pl_))
        return;
    slot[0] = -1;
    slot[1] = -1;
    slot[2] = -1;
    slot[3] = -1;
    int i = 0;
    if (0 < w4c2_g5aee6c) {
        do {
            if (!((W4c2Pl *)((char *)pl_ + (104)))->f4beef0(i)) {
                char *e = ((W4c2Tb *)&spell_table)->f4efe80(i);
                int k = W4C2_FLD(e, 32);
                if (k >= 0 && k < 4 && !(e[0] & 0xc) && (unsigned)W4C2_FLD(e, 16) == (unsigned)id && slot[k] < 0)
                    slot[k] = i;
            }
            i++;
        } while (i < w4c2_g5aee6c);
    }
    for (int j = 0; j < 4; j++) {
        int s = slot[j];
        if (s >= 0) {
            VM_PUSH_LOCALVAL(g, 1, s);
            g->exec_value(v.tag, LOM_SVV(v));
            int f = g->exit_flag;
            g->exit_flag = g->quit_flag;
            if (f)
                return;
        }
    }
}
