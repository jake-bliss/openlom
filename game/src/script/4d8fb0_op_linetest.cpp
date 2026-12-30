#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
extern void *win_primary_surface;
void __cdecl op_linetest(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    ScriptValue v;
    int a, b, c;
    float f1, f2;
    GameScript *g = vm;
    W4C4_POP_R(g, v);
    if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f2, &f1)) {
        W4C4_POP_R(g, v);
        if (script_value_decode(&v, &c, (int *)&f1, &f2)) {
            W4C4_POP_R(g, v);
            if (script_value_decode(&v, &b, (int *)&f1, &f2)) {
                W4C4_POP_R(g, v);
                if (!script_value_decode(&v, &a, (int *)&f1, &f2)) {
                    g->raise_error(0xe);
                    return;
                }
                W4c4Bm bm(win_primary_surface);
                bm.f4946d0(a, b, c, LOM_SLOT(vm), 0xffff);
                return;
            }
        }
    }
    g->throw_error(0xe);
}
