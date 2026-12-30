extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct Eff {
    int f00, f04;
    int val;                                     
    int id;                                      
    unsigned flags;                              
    int f14, f18;
    Eff *next;                                   
    int unit_effect_merge(Eff *list) __asm__("__ZN6G12Eff17unit_effect_mergeEPS_");                      
};
struct EffPool {
    Eff *unit_modifier_pool_alloc_node() __asm__("__ZN7G2dPool29unit_modifier_pool_alloc_nodeEv");
};
struct UnitObj {
    char p00[0x2c];
    char lom_gap_0[44]; Eff *lists[6];                               
    int count;                                   
};
struct USlot {
    char p00[0x18];
    char lom_gap_0[16]; Eff *effects;                                
    char p1c[0x4c - 0x1c];
    UnitObj *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void unit_add_effect(Eff *e) __asm__("__ZN5G12Sl15unit_add_effectEP6G12Eff");
char lom_gap_1[24]; };
struct InfSet {
    void f5261a0(int cap) __asm__("__ZN7T5261a010obj_5261a0Ei");
    void f526250(int id, int slot) __asm__("__ZN1T20army_helper_pair_addEii");
    int f5262b0() __asm__("__ZN6G12Set7f5262b0Ev");
    int f5262c0(int i, int *id, int *slot) __asm__("__ZN1T20army_helper_pair_getEiPiS0_");
    int f526210(int id, int slot) __asm__("__ZN1T21army_helper_pair_findEii");
};
struct InfArmy : Entity {
    char lom_gap_0[4]; int count;                                   
    char lom_gap_1[4]; char p50[0xc4 - 0x50];
    char lom_gap_2[108]; USlot slots[15];                             
};
extern InfSet g_5d2f20;
extern EffPool g_5d2f50;
extern int infect_proc;
extern int g_5d3814;
extern VmQ *game_script_vm;

void __cdecl army_helper_526300(InfArmy *a)
{
    if ((char)infect_proc == 0)
        return;
    g_5d2f20.f5261a0(0x2d);
    int k;
    for (k = 0; k < a->count; k++) {
        USlot *s = &a->slots[k];
        Eff *e;
        for (e = s->effects; e != 0; e = e->next)
            if (e->flags & 0x400)
                g_5d2f20.f526250(e->id, k);
        UnitObj *u = s->unit_get_figure_group();
        if (u != 0) {
            for (int j = 0; j < u->count; j++)
                for (e = u->lists[j]; e != 0; e = e->next)
                    if (e->flags & 0x400)
                        g_5d2f20.f526250(e->id, k);
        }
    }
    int n = g_5d2f20.f5262b0();
    for (int i = 0; i < n; i++) {
        int id, src;
        if (g_5d2f20.f5262c0(i, &id, &src) == 0)
            continue;
        int val = 0;
        Eff *e;
        for (e = a->slots[src].effects; e != 0; e = e->next) {
            if (e->id == id && (e->flags & 0x400)) {
                val = e->val;
                break;
            }
        }
        int from;
        UnitObj *u = a->slots[src].unit_get_figure_group();
        if (u != 0) {
            int cnt = u->count;
            int missing = 0;
            from = -1;
            for (int j = 0; j < cnt; j++) {
                int none = 1;
                for (e = u->lists[j]; e != 0; e = e->next) {
                    if (e->id == id && (e->flags & 0x400)) {
                        val = e->val;
                        from = j;
                        none = 0;
                        break;
                    }
                }
                if (none)
                    missing = 1;
                if (missing && from >= 0)
                    break;
            }
            if (missing && from >= 0) {
                Eff **pl = u->lists;
                for (k = 0; k < u->count; k++, pl++) {
                    int has = 0;
                    for (e = *pl; e != 0; e = e->next) {
                        if (e->id == id && (e->flags & 0x400)) {
                            has = 1;
                            break;
                        }
                    }
                    if (has)
                        continue;
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, id); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, val); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, a->id); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, src); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, a->id); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, src); }
                    game_script_vm->f4d05e0(infect_proc, LOM_GPAY(g_5d3814));
                    VmQ *vm = game_script_vm;
                    ScriptValue v;
                    LOM_POP_VALUE_RAISE(vm, v);
                    int r, fx;
                    float fl;
                    if (script_value_decode(&v, &r, &fx, &fl) == 0) {
                        vm->throw_error(0xe);
                        r = 0;
                    }
                    if (r == 0)
                        continue;
                    for (e = u->lists[from]; e != 0; e = e->next) {
                        if (e->id == id && (e->flags & 0x400) && e->unit_effect_merge(*pl) == 0) {
                            Eff *c = g_5d2f50.unit_modifier_pool_alloc_node();
                            if (c != 0) {
                                *c = *e;
                                c->next = *pl;
                                *pl = c;
                            }
                        }
                    }
                }
            }
        }
        for (k = 0; k < a->count; k++) {
            if (src == k || g_5d2f20.f526210(id, k) != 0)
                continue;
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, id); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, val); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, a->id); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, src); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, a->id); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, k); }
            game_script_vm->f4d05e0(infect_proc, LOM_GPAY(g_5d3814));
            VmQ *vm = game_script_vm;
            ScriptValue v = vm->pop_inline();
            int r;
            if (vmc_dec_int(&v, &r) == 0) {
                vm->throw_error(0xe);
                r = 0;
            }
            if (r == 0)
                continue;
            for (e = a->slots[src].effects; e != 0; e = e->next)
                if (e->id == id && (e->flags & 0x400))
                    a->slots[k].unit_add_effect(e);
            UnitObj *u2 = a->slots[src].unit_get_figure_group();
            if (u2 != 0 && from >= 0)
                for (e = u2->lists[from]; e != 0; e = e->next)
                    if (e->id == id && (e->flags & 0x400))
                        a->slots[k].unit_add_effect(e);
        }
    }
}
