#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_transferartifactandwield(GameScript *vm)
{LOM_UNSHIFTED("src/vm/42b4e0_op_transferartifactandwield.cpp: view unknown step: V:__Z27op_transferartifactandwieldP10GameScript:u2~2:74108@src/vm/42b4e0_op_transferartifactandwield.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t");
    LOM_SLOT_DECL(vm)
    int fx;
    float ff;
    char *u1, *u2;
    int to;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    unsigned t = v.tag & 0xff;
    int id = v.i;
    if (t != 1) {
        if (t == 2) {
            id = v.i >> 8;
        } else {
            if (t != 4)
                goto bad;
            id = (int)v.f;
        }
    }
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->throw_error(0xe);
        return;
    }
    if (fetch_unit(g, (EngUnit **)&u1)) {
        if (-1 < LOM_SLOT(vm) && LOM_SLOT(vm) < *(int *)(u1 + ( 152 ))) {
            v = g->pop_inline();
            t = v.tag & 0xff;
            to = v.i;
            if (t != 1) {
                if (t == 2) {
                    to = v.i >> 8;
                } else {
                    if (t != 4) {
bad:
                        g->raise_error(0xe);
                        return;
                    }
                    to = (int)v.f;
                }
            }
            if (!fetch_unit(g, (EngUnit **)&u2))
                return;
            if (-1 < to && to < *(int *)(u2 + (152))) {
                if (((B428840 *)(USLOT(u2, to)))->art_list_find_by_key(id) == 0) {
                    g->set_error_message(g_555da0);
                    return;
                }
                ((W4c1C429090 *)g_5aa12c)->f429090(LOM_P2I(u2), to, LOM_P2I(u1), LOM_SLOT(vm), id, 1);
                return;
            }
        }
        g->set_error_message(g_555df8);
    }
}
