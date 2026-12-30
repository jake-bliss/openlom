#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern GameScript *game_script_vm;
struct D4Slot {
    char p[0x18];
    void f49f3c0(int) __asm__("__ZN5G7Att7f49f3c0Ei");
};
struct D4Q {
    char p[0x400];
    char *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    void f52ff40(char *) __asm__("__ZN4D2Zk8sq_focusEP4D2Uf");
};
int __cdecl f4026a0(ScriptValue *, int *, int *, float *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
struct __attribute__((aligned(8))) D4Cls {
    char p[0xce8];
    char lom_gap_0[68]; int a[16];
    char lom_gap_1[4]; char slots[0x88 * 16];
    char lom_gap_2[256]; int f15a8;
    void cls_tick_4bb180();
};
void D4Cls::cls_tick_4bb180()
{
    int *d = a;
    for (int k = 0; k < 5; k++)
        d[k] = d[k + 5];
    char *sl = slots;
    for (int j = 0; j < 16; j++, sl += (152)) {
        int i = j;
        char *s = sl;
        if (i < 0 || i >= 16)
            s = 0;
        if (s) {
            int n = 0x32;
            if (generic_event_proc) {
                GameScript *vm = game_script_vm;
                VM_PUSH_LOCALVAL(vm, 1, f15a8);
                vm = game_script_vm;
                VM_PUSH_LOCALVAL(vm, 1, i);
                vm = game_script_vm;
                VM_PUSH_LOCALVAL(vm, 1, 10);
                game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                vm = game_script_vm;
                ScriptValue v;
                LOM_POP_VALUE_RAISE(vm, v);
                int fx;
                float fl;
                if (f4026a0(&v, &n, &fx, &fl) == 0)
                    vm->raise_error(0xe);
            }
            ((D4Slot *)(s + 0x18))->f49f3c0(n);
        }
    }
    if (f15a8 == g_5a7d90[local_player_record_index].f0) {
        char *r = ((D4Q *)&g_5a7d90[local_player_record_index])->sel_find_current_army();
        if (r)
            ((D4Q *)&g_5a7d90[local_player_record_index])->f52ff40(r);
    }
}
