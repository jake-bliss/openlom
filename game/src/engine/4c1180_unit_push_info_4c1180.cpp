#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
extern char game_script_vm[];
extern int political_attitude_change_proc, political_attitude_change_proc_value;
struct E2Gs4c1180 : E2Gf {
    int *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
    int unit_push_info(int *p);
};
#define E2PUSHA(v) \
    { \
        E2Vm *vm = *(E2Vm **)&game_script_vm; \
        int val = (v); \
        if (vm->f54 != 0) { \
            int *s = vm->f50; \
            int sp = vm->f54 - 1; \
            vm->f54 = sp; \
            s[sp * 2] = 1; \
            s[sp * 2 + 1] = val; \
        } else { \
            vm->f90 = 3; \
            vm->f4d4550(); \
            vm->f90 = 0; \
            vm->fa4 = 0; \
        } \
    }
#define E2PUSHB(v) \
    { \
        E2Vm *vm = *(E2Vm **)&game_script_vm; \
        int val = (v); \
        if (vm->f54 != 0) { \
            int sp = vm->f54 - 1; \
            vm->f54 = sp; \
            int *s = vm->f50; \
            s[sp * 2] = 1; \
            s[sp * 2 + 1] = val; \
        } else { \
            vm->f90 = 3; \
            vm->f4d4550(); \
            vm->f90 = 0; \
            vm->fa4 = 0; \
        } \
    }
int E2Gs4c1180::unit_push_info(int *p)
{
    ArmyUnit *u = (ArmyUnit *)f482ac0(*p, 0);
    if (u != 0 && u->f4c1cf0_2() != 0) {
        int *c = f485080(u->f5b0, 0x2f);
        if (c != 0) {
            int o = u->f5b8;
            char *pl = (o < 0 || o >= 16) ? 0 : (char *)this + ((lom_ix(o * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256);
            if (pl != 0) {
                int v = u->f421960();
                int q = v / -100;
                { E2Vm *vm = *(E2Vm **)&game_script_vm; int val = (u->f5b8); if (vm->f54 != 0) { int *s = vm->f50; int sp = vm->f54 - 1; vm->f54 = sp; lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1)); lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (val)); } else { vm->f90 = 3; vm->f4d4550(); vm->f90 = 0; vm->fa4 = 0; } };
                { E2Vm *vm = *(E2Vm **)&game_script_vm; int val = (c[(36)]); if (vm->f54 != 0) { int sp = vm->f54 - 1; vm->f54 = sp; int *s = vm->f50; lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1)); lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (val)); } else { vm->f90 = 3; vm->f4d4550(); vm->f90 = 0; vm->fa4 = 0; } };
                { E2Vm *vm = *(E2Vm **)&game_script_vm; int val = (q); if (vm->f54 != 0) { int *s = vm->f50; int sp = vm->f54 - 1; vm->f54 = sp; lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1)); lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (val)); } else { vm->f90 = 3; vm->f4d4550(); vm->f90 = 0; vm->fa4 = 0; } };
                (*(E2Vm **)&game_script_vm)->f4d09a0(political_attitude_change_proc, LOM_GPAY(political_attitude_change_proc_value), -3);
                return 1;
            }
        }
    }
    return 0;
}
