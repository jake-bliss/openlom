#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/script_push.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_order.h"
extern GameScript *game_script_vm;
extern int generic_event_proc, g_5a7d88, g_555148;
struct ArmyH : ArmyA {
    void army_helper_402da0(Entity *a);
    int f40a840(Entity *, Entity *, int) __asm__("__lom_abi_b34a85451d");
    int f40a8b0(Entity *, Entity *, int) __asm__("__lom_abi_8239c9f204");
    Entity *f401760(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
};
void ArmyH::army_helper_402da0(Entity *a)
{
    int lim;
    if (((ArmyUnit *)a)->f4205e0() != 0)
        lim = ((ArmyUnit *)a)->f420600();
    else
        lim = g_555148;
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t != 0 && ((ArmyUnit *)t)->f407d50() == 0 && t->owner != a->owner && ((ArmyUnit *)t)->army_is_visible_to_player(a->owner) != 0 && (((ArmyUnit *)t)->f420620() == 0 || ((ArmyUnit *)t)->gate_state_not_7_of() == 0)) {
        int d = (int)g_state.map.euclid(a->location, t->location);
        int dir = g_state.map.direction(a->location, t->location);
        if (dir == 8)
            goto stop;
        if (d <= 6) {
        if (f40a840(a, t, PF(a, int, 136)) == 0) {
            int w = f40a8b0(a, t, dir);
            if (w == -1) {
                ((ArmyUnit *)this)->army_step_toward(a, t, d, dir, 1, t->location);
                return;
            }
            if (PF(a, int, 136) != w) {
                ((ArmyUnit *)a)->army_tu_4193e0_3(w);
                return;
            }
        }
        PF(a, unsigned, 448) &= 0xffbfffff;
        a->flags |= 0x2000000;
        int *p = (int *)((ArmyOrder *)this)->path;
        lom_cst(8, &(p[0]),  (-1));
        lom_cst(8, &(p[(2)]),  (-1));
        lom_cst(8, &(p[(4)]),  (-1));
        lom_cst(8, &(p[(6)]),  (-1));
        lom_cst(8, &(p[(8)]),  (-1));
        lom_cst(8, &(p[(10)]),  (-1));
        lom_cst(8, &(p[(12)]),  (-1));
        lom_cst(8, &(p[(14)]),  (-1));
        lom_cst(8, &(p[(16)]),  (-1));
        lom_cst(8, &(p[(18)]),  (-1));
        lom_cst(8, &(p[(20)]),  (-1));
        lom_cst(8, &(p[(22)]),  (-1));
        lom_cst(8, &(p[(24)]),  (-1));
        lom_cst(8, &(p[(26)]),  (-1));
        lom_cst(8, &(p[(28)]),  (-1));
        if (generic_event_proc == 0)
            return;
        lom_cst(8, &(PF(this, int, 120)),  (lom_cld(8, &(a->owner))));
        lom_cst(8, &(PF(this, int, 128)),  (lom_cld(8, &(a->id))));
        lom_cst(8, &(PF(this, int, 136)),  (0));
        lom_cst(8, &(PF(this, int, 80)),  (lom_cld(8, &(t->id))));
        lom_cst(8, &(PF(this, int, 88)),  (lom_cld(8, &(t->id))));
        lom_cst(8, &(PF(this, int, 96)),  (0));
        GameScript *vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, a->id);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, 0);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, 1);
        game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
        vm = game_script_vm;
        ScriptValue v = vm->pop_inline();
        LOM_POP_NUMBER(vm, v, p);
        lom_cst(8, &(PF(this, int, 64)),  (lom_cld(8, &(t->location))));
        ((ArmyUnit *)p)->army_helper_4f1e60();
        return;
        }
        {
            if (((ArmyUnit *)this)->army_step_toward(a, t, d, dir, 6, t->location) != 0)
                return;
            Entity *n = f401760(a, ((ArmyOrder *)this)->dest, lim);
            if (n == 0)
                return;
            lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(n->id))));
            lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(n->id))));
            lom_cst(8, &(((ArmyOrder *)this)->dest),  (-1));
            lom_cst(8, &(((ArmyOrder *)this)->kind),  (2));
            return;
        }
    }
    ((ArmyUnit *)this)->army_reset_order_to_idle(a);
stop:
    ((ArmyUnit *)this)->army_helper_401730(a);
}
