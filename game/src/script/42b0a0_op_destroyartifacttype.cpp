#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_destroyartifacttype(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int fx;
    float ff;
    char *u;
    GameScript *g = vm;
    ScriptValue v = g->pop_inline();
    unsigned t = v.tag & 0xff;
    int id;
    switch (t) {
    case 1: id = v.i; break;
    case 2: id = v.i >> 8; break;
    case 4: id = (int)v.f; break;
    default:
        g->raise_error(0xe);
        return;
    }
    v = g->pop_inline();
    if (script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        if (fetch_unit(g, (EngUnit **)&u)) {
            if (-1 < LOM_SLOT(vm) && LOM_SLOT(vm) < LOM_UCOUNT(u)) {
                int *art = ((W4c1C42aec0 *)(USLOT(u, LOM_SLOT(vm))))->f42aec0(id);
                if (art != 0) {
                    if ((*(unsigned char *)(art + 4) & 0x1f) != 0)
                        ((W4c1C4282a0 *)(USLOT(u, LOM_SLOT(vm))))->art_list_set_wielded(LOM_UREALID(u), LOM_SLOT(vm), art[3], 0);
                    ((W4c1C428110 *)(USLOT(u, LOM_SLOT(vm))))->art_list_remove_artifact(art[3]);
                    return;
                }
                g->set_error_message(g_555da0);
                return;
            }
            g->set_error_message(g_555df8);
        }
        return;
    }
    g->throw_error(0xe);
}
