#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/script_push.h"
extern char game_script_vm[];
extern char select_army_proc[];
extern char select_army_proc_payload[];
extern char thief_notification_proc[];
extern char g_5a7ce8[];
extern char army_free_prisoner_pol_effect_proc[];
extern char g_5a7d08[];
extern char g_5aa12c[];
struct E2Uv : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f404ab0(int c) __asm__("__ZN10GameScript11raise_errorEi");
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct E2Ug {
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    int f52d160() __asm__("__ZN5G12Z57f52d160Ev");
    void selection_clear() __asm__("__ZN5G12Bt15selection_clearEv");
    int f47c9e0(int a) __asm__("__ZN1S1fEi$75dd1d66");
    int f421960() __asm__("__ZN4Self16army_total_valueEv");
    void army_release_prisoners() __asm__("__ZN5G8Ent22army_release_prisonersEv");
    void army_restore_from_prisoner() __asm__("__ZN5G8Ent26army_restore_from_prisonerEv");
    void army_make_prisoner_of(int *p) __asm__("__ZN5G8Ent21army_make_prisoner_ofEPc");
    void f410af0(int a) __asm__("__ZN1S1fEj$f0ece2e6");
    void army_set_held_prisoner(int *p) __asm__("__ZN5G8Ent22army_set_held_prisonerEPc");
    int f4c1c90(int a) __asm__("__ZN5G8Ent7f4c1c90Ej");
    int f414e50(int a, int *o) __asm__("__ZN5ArmyT16army_split_unitsEjPi");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};
struct E2Cs {
    int *f482ac0(int id, int z) __asm__("__ZN9GameState4findEii");
    int *f485080(int id, int m) __asm__("__ZN9GameState11lookup_armyEii");
};
#define E2SLOT ((E2Ug *)(LOM_P2I(&g_5a7d90) + local_player_record_index * 0x400))
struct E2Cl : E2Cs {
    int cm_vm_link(int *q);
};
int E2Cl::cm_vm_link(int *q)
{
    int *u = f482ac0(q[0], 0);
    if (u == 0)
        return 0;
    E2Ug *ug = (E2Ug *)u;
    int *e;
    int loc;
    if ((LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:100: []: object of unknown layout"), q[2]) != -1 && (char)(LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:100: []: object of unknown layout"), q[3]) == 2) {
        int *w = f482ac0((LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:101: []: object of unknown layout"), q[2]), 0);
        if (w == 0 || w[(36)] == u[(595)])
            goto L15b8;
        {
            int v = ug->f421960() / 0x32;
            if (v > 0x32)
                v = 0x32;
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (u[(595)]))) {} else { vm->error_code = 3; vm->f4d4550(); vm->error_code = 0; vm->error_aux = 0; } };
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (lom_cld(8, &(w[(36)]))))) {} else { vm->f404ab0(3); } };
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (v))) {} else { vm->error_code = 3; vm->f4d4550(); vm->error_code = 0; vm->error_aux = 0; } };
            (*(E2Uv **)&game_script_vm)->f4d09a0(political_attitude_change_proc, LOM_GPAY(political_attitude_change_proc_value), -3);
            if (((E2Ug *)&g_5aa12c)->f47c9e0(u[(595)]) != 0)
                goto L15b8;
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (u[(595)]))) {} else { vm->f404ab0(3); } };
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (0))) {} else { vm->f404ab0(3); } };
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (2))) {} else { vm->f404ab0(3); } };
            (*(E2Uv **)&game_script_vm)->f4d09a0(*(int *)&thief_notification_proc, LOM_GPAY(*(int *)&g_5a7ce8), -3);
        }
        goto L15b8;
    }
    if ((char)(LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:121: []: object of unknown layout"), q[3]) == 3) {
        int *z = f485080(u[(592)], 0x2f);
        if (z == 0)
            goto L15b8;
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (u[(595)]))) {} else { vm->f404ab0(3); } };
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (lom_cld(8, &(z[(36)]))))) {} else { vm->f404ab0(3); } };
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (lom_cld(8, &(u[(20)]))))) {} else { vm->f404ab0(3); } };
        (*(E2Uv **)&game_script_vm)->f4d09a0(*(int *)&army_free_prisoner_pol_effect_proc, LOM_GPAY(*(int *)&g_5a7d08), -3);
        if (((E2Ug *)&g_5aa12c)->f47c9e0(u[(595)]) != 0)
            goto L15b8;
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (u[(595)]))) {} else { vm->f404ab0(3); } };
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (0))) {} else { vm->f404ab0(3); } };
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (3))) {} else { vm->f404ab0(3); } };
        goto L1988;
    }
    if ((char)(LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:136: []: object of unknown layout"), q[3]) != 1)
        goto L15b8;
    if (((E2Ug *)&g_5aa12c)->f47c9e0(u[(36)]) != 0) {
        if (((E2Ug *)&g_5aa12c)->f47c9e0(u[(595)]) != 0)
            goto L15b8;
    }
    { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (u[(595)]))) {} else { vm->f404ab0(3); } };
    { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (lom_cld(8, &(u[(36)]))))) {} else { vm->f404ab0(3); } };
    { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (1))) {} else { vm->error_code = 3; vm->f4d4550(); vm->error_code = 0; vm->error_aux = 0; } };
L1988:
    (*(E2Uv **)&game_script_vm)->f4d09a0(*(int *)&thief_notification_proc, LOM_GPAY(*(int *)&g_5a7ce8), -3);
L15b8:
    e = f485080(u[(592)], 0x2f);
    if (ug->f4c1c90((LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:149: []: object of unknown layout"), q[1])) != 0) {
        if (e != 0) {
            loc = e[(594)];
            ((E2Ug *)e)->army_release_prisoners();
            ((E2Ug *)e)->f420630();
        }
        if (ug->f420560() != 0 && (u[( 24 )] & 0x20) != 0 && u[( 20 )] == E2SLOT->f52d160()) {
            E2SLOT->selection_clear();
            (*(E2Uv **)&game_script_vm)->f4d05e0(*(int *)&select_army_proc, LOM_GPAY(*(int *)&select_army_proc_payload));
        }
    } else {
        if (ug->f414e50((LOM_UNSHIFTED("src/eng/4c13a0_cm_vm_link_4c13a0.cpp:160: []: object of unknown layout"), q[1]), &loc) == 0)
            return 1;
        {
            int *a = f482ac0(u[(20)], 0);
            int *b = f482ac0(loc, 0);
            if (a != 0) {
                ((E2Ug *)a)->army_restore_from_prisoner();
                ((E2Ug *)a)->f4176d0(0);
            }
            if (b != 0) {
                ((E2Ug *)b)->army_restore_from_prisoner();
                ((E2Ug *)b)->f4176d0(0);
                ((E2Ug *)b)->v11();
                ((E2Ug *)b)->f420630();
                ((E2Ug *)b)->army_make_prisoner_of(e);
                ((E2Ug *)b)->f410af0(-1);
                ((E2Ug *)e)->army_set_held_prisoner((int *)b);
                ((E2Ug *)e)->f420630();
            }
            if (((E2Ug *)a)->f420560() != 0 && (a[( 24 )] & 0x20) != 0 && a[( 20 )] == E2SLOT->f52d160()) {
                E2SLOT->selection_clear();
                (*(E2Uv **)&game_script_vm)->f4d05e0(*(int *)&select_army_proc, LOM_GPAY(*(int *)&select_army_proc_payload));
            }
        }
    }
    return 1;
}
