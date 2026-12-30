#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
extern char g_555b78[];
extern char g_555ba0[];
extern char g_555bb0[];
extern char g_555bd0[];
struct SlotQL {
    Entity *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    int f527e60(int, int) __asm__("__ZN1T19army_helper_set_f10Eii");
    int f527d00(int, int) __asm__("__ZN4Self13unit_set_dataEiPi");
};
extern GameScript *game_script_vm;
extern int reset_unit_modifiers_proc;
extern int g_5a7cf8;
#define S(a) ((char *)(a))
void __cdecl script_set_unit_data(Entity *e, int slot, int kind, char *vm)
{LOM_UNSHIFTED("src/eng/41de50_script_set_unit_data.cpp: view unknown step: A:__Z20script_set_unit_dataP6EntityiiPc:0 + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t"); LOM_UNSHIFTED("src/eng/41de50_script_set_unit_data.cpp: view unknown step: A:__Z20script_set_unit_dataP6EntityiiPc:0 + 0x0 as T:E4Cp@src/eng/5274b0_unit_change_type.cpp");
    union {
        int i;
        float f;
    } val;
    int t, a, b, res;
    Entity *c = 0;
    if (e == 0) {
        ((GameScript *)vm)->set_error_message(S(LOM_P2I(&g_555bd0)));
        if (PF(vm, int, 168) < PF(vm, int, 172)) {
            PF(vm, int, 168)++;
            return;
        }
        PF(vm, int, 248) = 6;
        ((GameScript *)vm)->report();
        PF(vm, int, 248) = 0;
        PF(vm, int, 288) = 0;
        return;
    }
    if (slot < 0 || slot >= PF(e, int, 152)) {
        ((GameScript *)vm)->set_error_message(S(LOM_P2I(&g_555bb0)));
        if (PF(vm, int, 168) < PF(vm, int, 172)) {
            PF(vm, int, 168)++;
            return;
        }
        PF(vm, int, 248) = 6;
        ((GameScript *)vm)->report();
        PF(vm, int, 248) = 0;
        PF(vm, int, 288) = 0;
        return;
    }
    if (PF(vm, int, 168) < PF(vm, int, 172)) {
        int n = ++PF(vm, int, 168);
        int *st = PF(vm, int *, 160);
        t = lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)]));
        val.i = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)]));
    } else {
        ((GameScript *)vm)->raise_error(6);
        t = 0;
    }
    switch (t & 0xff) {
    case 1:
        a = val.i;
        b = val.i << 8;
        break;
    case 2:
        b = val.i;
        a = val.i >> 8;
        break;
    case 4:
        b = (int)(val.f * 256.0);
        a = (int)val.f;
        break;
    default:
        ((GameScript *)vm)->set_error_message(S(LOM_P2I(&g_555ba0)));
        return;
    }
    res = -1;
    if (kind == 0x98) {
        c = ((SlotQL *)(USLOT(e, slot)))->unit_get_figure_group();
        if (c)
            res = PF(c, int, 136);
    }
    {
        SlotQL *s = (SlotQL *)(USLOT(e, slot));
        if (s->f527e60(kind, b) == 0) {
            if (s->f527d00(kind, a) == 0)
                ((GameScript *)vm)->set_error_message(S(LOM_P2I(&g_555b78)));
        }
    }
    if (kind == 0x96)
        ((Entity *)e)->vslot11();
    if (res > 0 && PF(c, int, 136) > res) {
        GameScript *u = game_script_vm;
        if (u->sp) {
            int n = --u->sp;
            int *st = PF(u, int *, 160);
            lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (1));
            lom_cst ( 8 , & ( st[( ( ( lom_ix ( n * 2 + 1) * 4 - 4 ) / 8 * 16 + 8 ) / 4 ) ] ) , ( ( lom_cld ( 8 , & e->id ) ) ));
        } else {
            u->error_code = 3;
            u->report();
            u->error_code = 0;
            u->error_aux = 0;
        }
        u = game_script_vm;
        if (u->sp) {
            int n = --u->sp;
            int *st = PF(u, int *, 160);
            lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (1));
            lom_cst(8, &(st[(((lom_ix(n * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (slot));
        } else {
            u->error_code = 3;
            u->report();
            u->error_code = 0;
            u->error_aux = 0;
        }
        game_script_vm->exec_checked(reset_unit_modifiers_proc, LOM_GPAY(g_5a7cf8), -2);
    }
    return;
}
