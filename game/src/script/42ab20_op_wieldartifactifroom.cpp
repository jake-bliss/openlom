#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
void __cdecl op_wieldartifactifroom(GameScript *vm)
{
    ScriptValue v = w4b1_pop(vm);
    int a, idx;
    if (!vm_conv_int(v, &a))
        goto bad;
    v = w4b1_pop(vm);
    if (!vm_conv_int(v, &idx))
        goto bad;
    {
        char *u;
        if (!fetch_unit(vm, (EngUnit **)&u))
            return;
        if (idx >= 0 && idx < LOM_UCOUNT(u)) {
#ifdef __LP64__
            {
                long *w = (long *)USLOT(u, idx);
                lom_dbg_tn("wf", idx, LOM_UCOUNT(u), (long)u, (long)w);
                lom_dbg_tn("wf1", w[0], w[1], w[2], w[3]);
                lom_dbg_tn("wf2", w[4], w[5], w[6], w[7]);
                lom_dbg_tn("wf3", w[8], w[9], w[10], w[11]);
            }
#endif
            char *r = ((W4b1_428840 *)(USLOT(u, idx)))->art_list_find_by_key(a);
            if (r == 0) {
                vm->set_error_message(g_555da0);
                return;
            }
            if (((W4b1_428840 *)(USLOT(u, idx)))->art_list_can_wield(r))
                ((W4b1_428840 *)(USLOT(u, idx)))->art_list_set_wielded(LOM_UREALID(u), idx, *(int *)(r + 0xc), 1);
            return;
        }
        vm->set_error_message(g_555df8);
    }
    return;
bad:
    w4b1_raise(vm, 0xe);
}
