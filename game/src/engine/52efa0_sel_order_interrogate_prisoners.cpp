#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g12z5.h"
#define D5PUSH(vm, X) \
    do { \
        ScriptValue v_; \
        v_.tag = 1; \
        v_.i = (X); \
        if ((vm)->sp != 0) { \
            ScriptValue *s_ = (vm)->stack; \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            s_[n_] = v_; \
        } else { \
            (vm)->throw_error(3); \
        } \
    } while (0)
struct __attribute__((aligned(8))) D5U {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[0x5b0 - 0x2c];
    char lom_gap_2[868]; int f5b0;
    char lom_gap_3[4]; char p5b4[0x5c8 - 0x5b4];
    char f5c8;
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
};
extern int script_interrogate_prisoner_proc;
extern int script_interrogate_prisoner_proc_value;
extern int generic_event_proc;
extern int g_5a7d88;
extern GameScript *game_script_vm;
extern int __cdecl f4026a0(ScriptValue *, int *, int *, float *);
void __cdecl sel_order_interrogate_prisoners(void)
{
    D5U *u;
    D5U *p;
    int id;
    ScriptValue v;
    int ia;
    int ib;
    float fc;
    id = ((G12Z5 *)&g_5a7d90[local_player_record_index])->f52d160();
    u = (D5U *)g_state.lookup_army(id, 0x2f);
    if (u != 0 && u->army_is_prisoner() != 0 && u->f5c8 < 3) {
        p = (D5U *)g_state.lookup_army(u->f5b0, 0x2f);
        if (p != 0 && p->army_has_prisoners() != 0) {
            GameScript *vm = game_script_vm;
            D5PUSH(vm, lom_cld ( 8 , & ( p->f28) ) );
            vm = game_script_vm;
            D5PUSH(vm, lom_cld ( 8 , & ( u->f28) ) );
            game_script_vm->exec_value(script_interrogate_prisoner_proc, LOM_GPAY(script_interrogate_prisoner_proc_value));
        }
    }
    if (u != 0 && u->army_is_prisoner() != 0 && u->f5c8 >= 3 && generic_event_proc != 0) {
        GameScript *vm = game_script_vm;
        D5PUSH(vm, -1);
        vm = game_script_vm;
        D5PUSH(vm, -1);
        vm = game_script_vm;
        D5PUSH(vm, 12);
        game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
        vm = game_script_vm;
        if (vm->sp < vm->stack_limit) {
            ScriptValue *sp_ = vm->stack;
            int n_ = vm->sp + 1;
            vm->sp = n_;
            v = sp_[n_ - 1];
        } else {
            vm->raise_error(6);
            ScriptValue z;
            z.tag = 0;
            LOM_SVW(z, LOM_SVV(v));
            v = z;
        }
        if (script_value_decode(&v, &ia, &ib, &fc) == 0)
            vm->raise_error(0xe);
    }
}
