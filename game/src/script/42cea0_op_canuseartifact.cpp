#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" lom_iptr lom_4298a0(void *, int, int *, int *) __asm__("__ZN7G1DTab219world_find_artifactEiPiS0_");
#endif
void __cdecl op_canuseartifact(GameScript *vm)
{
    int id;
    if (!vm_conv_int(w4b1_pop(vm), &id)) {
        vm->raise_error(0xe);
        return;
    }
    char *u;
    int idx;
    if (!fetch_unit2(vm, (EngUnit **)&u, &idx))
        return;
    int k, o;
    char *r = ((W4b1_429560 *)u)->army_find_artifact_in_units(id, &k);
    if (r == 0) {
#ifdef __LP64__
        r = (char *)lom_4298a0(g_5aa12c, id, &o, &k);
#else
        r = (char *)((B4298a0 *)g_5aa12c)->f4298a0(id, &o, &k);
#endif
        if (r == 0) {
            vm->set_error_message(g_555de4);
            W4B1_PUSH_RET(vm, 0, full);
        }
    }
    {
        int res = ((W4b1_42c500 *)r)->art_unit_can_use_spell(LOM_UREALID(u), idx, 0);
        W4B1_PUSH_RET(vm, res ? -1 : 0, full);
    }
full:
    w4b1_raise(vm, 3);
}
