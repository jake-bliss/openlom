#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
static inline void d5_pi(GameScript *vm, int x)
{
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    vm->push_value(v);
}
struct D5Ent {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    D5Ent *next;
};
struct D5Grp {
    char p00[0x2c];
    char lom_gap_0[44]; D5Ent *heads[1];
    char p30[0x44 - 0x30];
    char lom_gap_1[20]; int cnt;
};
struct D5Lst {
    char p00[0x18];
    char lom_gap_0[16]; D5Ent *head;
    D5Grp *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void unit_enum_effects(GameScript *vm, unsigned tag, lom_svpay payload);
};
void D5Lst::unit_enum_effects(GameScript *vm, unsigned tag, lom_svpay payload)
{
    D5Ent *e;
    for (e = head; e != 0; e = e->next) {
        d5_pi(vm, e->f00);
        d5_pi(vm, e->f04);
        d5_pi(vm, e->f0c);
        d5_pi(vm, e->f10);
        d5_pi(vm, e->f14);
        d5_pi(vm, e->f18);
        LOM_PUSH_INT_RAISE(vm, (1), (e->f08));
        vm->exec_value(tag, payload);
        int old = vm->exit_flag;
        vm->exit_flag = vm->quit_flag;
        if (old != 0)
            return;
    }
    D5Grp *g = unit_get_figure_group();
    if (g != 0) {
        int i = 0;
        if (0 < g->cnt) {
            D5Ent **pp = g->heads;
            do {
                for (e = *pp; e != 0; e = e->next) {
                    LOM_PUSH_INT_RAISE(vm, (1), (e->f00));
                    d5_pi(vm, e->f04);
                    LOM_PUSH_INT_RAISE(vm, (1), (e->f0c));
                    d5_pi(vm, e->f10);
                    d5_pi(vm, e->f14);
                    LOM_PUSH_INT_RAISE(vm, (1), (e->f18));
                    d5_pi(vm, e->f08);
                    vm->exec_value(tag, payload);
                    int old = vm->exit_flag;
                    vm->exit_flag = vm->quit_flag;
                    if (old != 0)
                        return;
                }
                i++;
                pp++;
            } while (i < g->cnt);
        }
    }
}
