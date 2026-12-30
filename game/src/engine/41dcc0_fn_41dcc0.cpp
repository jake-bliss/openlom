#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/script_push.h"
struct __attribute__((aligned(8))) UD {
    char b[0x4c];
    int unit_get_special_attr(int key, int *out) __asm__("__ZN5G12Sl21unit_get_special_attrEiPi");
    int f5271e0(int key, int *out) __asm__("__ZN5G12Sl7f5271e0EiPi");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) A {
    char p00[0x4c];
    char lom_gap_0[76]; int count;
    char lom_gap_1[4]; char p50[0xc4 - 0x50];
    char lom_gap_2[108]; UD units[1];
};
extern char g_msg_555b88[];
extern char g_msg_555b58[];
extern char g_msg_555b78[];
void __cdecl go(A *a, int idx, int key, GameScript *vm)
{
    int o1 = (int)a;
    int o2 = idx;
    if (a == 0) {
        vm->set_error_message(g_msg_555b88);
        LOM_PUSH_FIELDS(vm, (1), 0);
        return;
    }
    if (idx < 0 || a->count <= idx) {
        vm->set_error_message(g_msg_555b58);
        LOM_PUSH_FIELDS(vm, (1), 0);
        return;
    }
    UD *u = &a->units[idx];
    if (u->unit_get_special_attr(key, &o1) != 0) {
        LOM_PUSH_FIELDS(vm, (1), o1);
        return;
    }
    if (u->f5271e0(key, &o2) != 0) {
        LOM_PUSH_FIELDS(vm, (2), o2);
        return;
    }
    LOM_PUSH_FIELDS(vm, (1), 0);
    vm->set_error_message(g_msg_555b78);
}
