#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct __attribute__((aligned(8))) A {
    char p00[0x1c];
    char lom_gap_0[28]; int v1c;
    char lom_gap_1[4]; char p20[0x10];
    char lom_gap_2[16]; int v30;
    char lom_gap_3[4]; char p34[0x10];
    char lom_gap_4[16]; int v44;
    char lom_gap_5[4]; int v48;
    char lom_gap_6[4]; int v4c;
    char lom_gap_7[4]; int v50;
    char lom_gap_8[4]; char p54[0x68 - 0x54];
    char lom_gap_9[12]; int v68;
    char lom_gap_10[4]; char p6c[0x548 - 0x6c];
    char lom_gap_11[752]; int v548;
    int v54c;
    int v550;
    unsigned f4192c0() __asm__("__ZN5ArmyH22army_min_movement_leftEv");
    lom_iptr f41da20() __asm__("__ZN6ArmySl16army_slot_41da20Ev");
};
extern char g_msg_555a04[];
extern char g_msg_5559e4[];
void __cdecl go(A *a, int what, GameScript *vm)
{
    char *msg;
    if (a == 0) {
        msg = g_msg_555a04;
        goto fail;
    }
    switch (what) {
    case 0:
        LOM_PUSH_INT_RAISE(vm, (1), (lom_cld(8, &(a->v4c))));
        return;
    case 1:
        vm->push(1, LOM_SVN(a->v1c));
        return;
    case 2:
        vm->push(1, LOM_SVN(a->v48));
        return;
    default:
        msg = g_msg_5559e4;
        goto fail;
    case 7:
        LOM_PUSH_INT_RAISE(vm, (1), (lom_cld(8, &(a->v50))));
        return;
    case 8:
        vm->push(1, LOM_SVN(a->f4192c0()));
        return;
    case 9: {
        lom_iptr r = a->f41da20();
#ifdef __LP64__
        do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((8))); s_[n_].p = (lom_i2p<void *>(r)); } else { (vm)->raise_error(3); } } while (0);
#else
        VM_PUSH_RAISE(vm, 8, i, r);
#endif
        return;
    }
    case 10:
        vm->push(1, LOM_SVN(a->v68));
        return;
    case 11:
        vm->push(1, LOM_SVN(a->v548));
        return;
    case 12:
        LOM_PUSH_INT_RAISE(vm, (1), (a->v54c));
        return;
    case 13:
        vm->push(1, LOM_SVN(a->v550));
        return;
    case 14:
        vm->push(1, LOM_SVN(a->v30));
        return;
    case 15:
        LOM_PUSH_INT_RAISE(vm, (1), (lom_cld(8, &(a->v44))));
        return;
    }
fail:
    vm->set_error_message(msg);
    vm->push(1, LOM_SVN(0));
}
