#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/tips_text.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"

struct E1Nb {
    void f455850(int *a, int *b, int *c, int *d, int *e) __asm__("__ZN8G3AArmy59army_get5EPiS0_S0_S0_S0_");
};
struct E1Mp : Map {
    void combat_step();
};
extern E1Nb g_5ae8e8;
extern unsigned char g_5ae935;
extern int g_5ae92c;
extern GameScript *game_script_vm;
extern int generic_event_proc;
extern int g_5a7d88;

#define E1CHK(X, Y) \
    do { \
        int c = loc_index(X, Y); \
        c = loc_find_id_of_class(c, 0); \
        if (c != -1 && c != g_5ae92c) \
            return; \
    } while (0)

#define E1PUSH(T, V) \
    do { \
        GameScript *vm = game_script_vm; \
        ScriptValue nv; \
        nv.tag = T; \
        nv.i = V; \
        if (vm->sp != 0) { \
            int s = vm->sp - 1; \
            vm->sp = s; \
            ScriptValue *st = vm->stack; \
            st[s] = nv; \
        } else { \
            vm->error_code = 3; \
            vm->script_report_current_error(); \
            vm->error_code = 0; \
            vm->error_aux = 0; \
        } \
    } while (0)

void E1Mp::combat_step()
{
    unsigned char st = g_5ae935;
    if (st == 8)
        return;
    if (st != 6 && st != 7)
        return;
    int y, x, dir, e5, arr[1];
    ScriptValue pv;
    g_5ae8e8.f455850(&x, &y, &dir, arr, &e5);
    E1CHK(x, y);
    if (dir == 0) {
        E1CHK(x - 1, y);
        E1CHK(x + 1, y);
        int i = 0;
        do {
            E1CHK(i + x - 2, y + 1);
            i++;
        } while (i < 5);
    } else if (dir == 4) {
        E1CHK(x - 1, y);
        E1CHK(x + 1, y);
        int i = 0;
        do {
            E1CHK(i + x - 2, y - 1);
            i++;
        } while (i < 5);
    } else if (dir == 2) {
        E1CHK(x, y - 1);
        E1CHK(x + 1, y + 1);
        int i = 0;
        do {
            E1CHK(x - 1, i + y - 2);
            i++;
        } while (i < 5);
    } else {
        E1CHK(x, y - 1);
        E1CHK(x + 1, y + 1);
        int i = 0;
        do {
            E1CHK(x + 1, i + y - 2);
            i++;
        } while (i < 5);
    }
    if (st == 6) {
        ArmyUnit *o = g_state.find_unit(g_5ae92c, 0);
        if (o == 0)
            return;
        o->f41efa0(0xf);
        g_5ae935 = 7;
        o->vslot11();
        touch_cells_456e70(x, y, dir);
        cell_mask_edit_456670(x, y, dir, 0);
        return;
    }
    ArmyUnit *o = g_state.find_unit(g_5ae92c, 0);
    if (o == 0)
        return;
    o->f41efa0(0x15);
    g_5ae935 = 6;
    o->vslot11();
    touch_cells2_456fe0(x, y, dir);
    cell_mask_edit_456670(x, y, dir, 1);
    if (generic_event_proc == 0)
        return;
    E1PUSH(1, 0);
    E1PUSH(1, 0);
    E1PUSH(1, 0xb);
    game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
    GameScript *vm = game_script_vm;
    if (vm->sp < vm->stack_limit) {
        int s = vm->sp + 1;
        vm->sp = s;
        pv = vm->stack[s - 1];
    } else {
        vm->error_code = 6;
        vm->script_report_current_error();
        vm->error_code = 0;
        vm->error_aux = 0;
        pv.tag = 0;
    }
    switch (pv.tag & 0xff) {
    case 1:
    case 2:
    case 4:
        break;
    default:
        vm->error_code = 0xe;
        vm->script_report_current_error();
        vm->error_code = 0;
        vm->error_aux = 0;
    }
}
