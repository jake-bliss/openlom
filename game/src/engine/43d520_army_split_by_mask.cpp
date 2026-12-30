extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
struct VmX : GameScript {
    void f4d05e0(unsigned tag, lom_svpay payload) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern VmX *game_script_vm;
extern int army_changed_proc;
extern int g_5a7bf8;
struct LfA : ArmyC {
    int army_split_by_mask(unsigned mask);
};
int LfA::army_split_by_mask(unsigned mask)
{
    int n = 0;
    unsigned m = mask;
    int i;
    for (i = 0; i < unit_count; i++) {
        if (m & 1)
            n++;
        m >>= 1;
    }
    if (n != 0) {
    ArmyC *a = new ArmyC;
    lom_cst(8, &(PF(a, int, 136)),  ((lom_cld(8, &(*(int *)((char *)this + (136)))))));
    lom_cst(8, &(a->f48),  (lom_cld(8, &(f48))));
    m = mask;
    for (i = 0; i < unit_count; i++) {
        if (m & 1) {
#ifdef __LP64__
            lom_urow_copy(&a->slots[a->unit_count], &slots[i], 1);
#else
            a->slots[a->f4c] = slots[i];
#endif
            a->unit_count++;
            lom_cst(8, &((*(int *)((char *)(&slots[i]) + (40)))),  (0));
            lom_cst(8, &((*(int *)((char *)(&slots[i]) + (48)))),  (0));
            lom_cst(8, &((*(int *)((char *)(&slots[i]) + (32)))),  (0));
            lom_cst(8, &((*(int *)((char *)(&slots[i]) + (0)))),  (-1));
        }
        m >>= 1;
    }
    int j = 0;
    int c = unit_count;
    for (int k = 0; k < c; k++) {
        if (PF(&slots[j], int, 0) < 0) {
            for (int q = j + 1; q < unit_count; q++)
#ifdef __LP64__
                lom_urow_copy(&slots[q - 1], &slots[q], 1);
#else
                slots[q - 1] = slots[q];
#endif
            unit_count--;
            SlotM6 *e = &slots[unit_count];
            lom_cst(8, &(PF(e, int, 40)),  (0));
            lom_cst(8, &(PF(e, int, 48)),  (0));
            lom_cst(8, &(PF(e, int, 32)),  (0));
        } else
            j++;
    }
    ((GS6 *)&g_state)->map.insert_entity(a, loc1c);
    if (a->f48 == local_player_record_index)
        game_script_vm->f4d05e0(army_changed_proc, LOM_GPAY(g_5a7bf8));
    a->vslot11();
    return 1;
    }
    return 0;
}
