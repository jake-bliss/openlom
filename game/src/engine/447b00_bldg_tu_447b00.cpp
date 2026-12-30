extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/script_push.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy, strlen)
struct PrDef {
    char p00[0x1c];
    char lom_gap_0[28]; int kind;                                    
    char lom_gap_1[4]; char p20[0x14c - 0x20];
    char lom_gap_2[60]; ScriptValue promo_arg;                       
    char p154[0x164 - 0x154];
    int promotes;                                
};
struct PrSlot {
    int def;
    char lom_gap_0[4]; int f04; char lom_gap_1[4]; int  f08;
    int xp;                                      
    int val;                                     
    lom_iptr f14; lom_iptr  f18; lom_iptr  f1c;                      
    int uid;                                     
    char lom_gap_2[4]; unsigned char fl;                            
    char p25[3];
    char lom_gap_3[4]; char name[0x20];                             
    char lom_gap_4[8]; int f48;
    PrSlot() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");                                    
    ~PrSlot() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");                                   
    int unit_get_special_effect(int) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void unit_get_attr_total(int stat, int *out) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    LOM_VPI f5291a0() __asm__("__ZN5G12Sl7f5291a0Ev");
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int f5228b0(int army, int k) __asm__("__ZN4D2Rq14unit_get_levelEii");
    void unit_set_special_effect(int, int) __asm__("__ZN5G12Sl23unit_set_special_effectEii");
    void f529e40(int);
#ifdef __LP64__
    void f529e40(unsigned a, int b, unsigned *p3, int *p4) __asm__("__ZN5D2P9c7vm_convEjiPjPi");
#endif
    void unit_slot_release() __asm__("__ZN5G12St17unit_slot_releaseEv");
    int unit_slot_init(int def, unsigned fl) __asm__("__ZN5G12Sl14unit_slot_initEij");
};
struct GsPr : GameState {
    int f4852e0(Entity *army, int k, int *q, int *rank);
};
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern int generic_event_proc, g_5a7d88;
extern int special_building_proc, g_5aa18c;
extern int unit_level_range_proc, unit_level_range_proc_payload;
extern char g_556850[], g_556858[];
extern VmQ *game_script_vm;

#ifdef __LP64__
extern int __stdcall army_ref_id(int *p);
#endif

struct BldgPr : Entity {
    void bldg_tu_447b00();
};

void BldgPr::bldg_tu_447b00()
{
    ArmyUnit *a = stationed_army();
    if (a == 0)
        return;
    for (int k = 0; k < stationed_army()->unit_count; k++) {
        a = stationed_army();
        PrSlot *s = (PrSlot *)&a->slots[k];
        int di = s->def;
        PrDef *d = (di >= 0 && di < g_5cd2f0 && g_5cd2f4 != 0) ? (PrDef *)(g_5cd2f4 + ((lom_ix(di * 1000) - 0) / 1000 * 1104 + 0)) : 0;
        if (d == 0 || d->kind != 2 || s->unit_get_special_effect(2) != 0 ||
            (((PrSlot *)&stationed_army()->slots[k])->fl & 1))
            continue;
        int need;
        ((PrSlot *)&stationed_army()->slots[k])->unit_get_attr_total(0x2e, &need);
        if (((PrSlot *)&stationed_army()->slots[k])->xp >= need) {
            if (((PrSlot *)&stationed_army()->slots[k])->f5291a0()) {
                if (((PrSlot *)&stationed_army()->slots[k])->unit_is_leader()) {
                    if (((PrSlot *)&stationed_army()->slots[k])->f5228b0(stationed_army()->id, k) < 0xc) {
                        ((PrSlot *)&stationed_army()->slots[k])->unit_set_special_effect(2, 1);
                        int q, rank;
#ifdef __LP64__
                        ((PrSlot *)&stationed_army()->slots[k])->f529e40(
                            army_ref_id((int *)stationed_army()), k, (unsigned *)&q, &rank);
#else
                        ((PrSlot *)&PF(this, ArmyA *, 0x48)->slots[k])->f529e40(
                            ((GsPr *)&g_state)->f4852e0(PF(this, ArmyA *, 0x48), k, &q, &rank));
#endif
                        ((PrSlot *)&stationed_army()->slots[k])->val = (rank + 5) << 8;
                        if (generic_event_proc != 0) {
                            LOM_PUSH_INT_RAISE(game_script_vm, (1), (LOM_UNSHIFTED("src/eng/447b00_bldg_tu_447b00.cpp:88: rd: access through a polymorphic slot"), (stationed_army()->id)));
                            LOM_PUSH_INT_RAISE(game_script_vm, (1), (k));
                            LOM_PUSH_INT_RAISE(game_script_vm, (1), (3));
                            game_script_vm->f4d09a0(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                            VmQ *vm = game_script_vm;
                            ScriptValue v = vm->pop();
                            int r, fx;
                            float ff;
                            if (script_value_decode(&v, &r, &fx, &ff) == 0)
                                vm->throw_error(0xe);
                        }
                    }
                } else if (((PrSlot *)&stationed_army()->slots[k])->f5228b0(stationed_army()->id, k) < 10) {
                    ((PrSlot *)&stationed_army()->slots[k])->unit_set_special_effect(2, 1);
                    int q, rank;
#ifdef __LP64__
                    ((PrSlot *)&stationed_army()->slots[k])->f529e40(
                        army_ref_id((int *)stationed_army()), k, (unsigned *)&q, &rank);
#else
                    ((PrSlot *)&PF(this, ArmyA *, 0x48)->slots[k])->f529e40(
                        ((GsPr *)&g_state)->f4852e0(PF(this, ArmyA *, 0x48), k, &q, &rank));
#endif
                    ((PrSlot *)&stationed_army()->slots[k])->val = (rank + 5) << 8;
                    if (generic_event_proc != 0) {
                        LOM_PUSH_INT_RAISE(game_script_vm, (1), (LOM_UNSHIFTED("src/eng/447b00_bldg_tu_447b00.cpp:112: rd: access through a polymorphic slot"), (stationed_army()->id)));
                        LOM_PUSH_INT_RAISE(game_script_vm, (1), (k));
                        LOM_PUSH_INT_RAISE(game_script_vm, (1), (3));
                        game_script_vm->f4d09a0(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                        VmQ *vm = game_script_vm;
                        ScriptValue v = vm->pop();
                        int r, fx;
                        float ff;
                        if (script_value_decode(&v, &r, &fx, &ff) == 0)
                            vm->throw_error(0xe);
                    }
                }
            }
            if (d->promotes == 2 &&
                ((PrSlot *)&stationed_army()->slots[k])->f5228b0(stationed_army()->id, k) == 5 &&
                (char)special_building_proc != 0) {
                int nd = -1;
                char old[32];
                strcpy(old, ((PrSlot *)&stationed_army()->slots[k])->name);
                LOM_PUSH_INT_RAISE(game_script_vm, (1), (PF(this, short, 170)));
                LOM_PUSH_INT_RAISE(game_script_vm, (1), (0));
                LOM_PUSH_INT_RAISE(game_script_vm, (1), (0));
                LOM_PUSH_INT_RAISE(game_script_vm, (1), (0));
                game_script_vm->f4d05e0(special_building_proc, LOM_GPAY(g_5aa18c));
                VmQ *vm = game_script_vm;
                ScriptValue v = vm->pop();
                int fx;
                float ff;
                if (script_value_decode(&v, &nd, &fx, &ff) == 0) {
                    vm->throw_error(0xe);
                } else {
                    PrDef *nd_ = (nd >= 0 && nd < g_5cd2f0 && g_5cd2f4 != 0) ? (PrDef *)(g_5cd2f4 + ((lom_ix(nd * 1000) - 0) / 1000 * 1104 + 0)) : 0;
                    if (nd_ != 0) {
                        PrSlot ns;
                        ns.uid = next_object_uid;
                        if (ns.unit_slot_init(nd, *(unsigned *)&((PrSlot *)&stationed_army()->slots[k])->fl)) {
                            next_object_uid++;
                            LOM_PUSH_INT_RAISE(game_script_vm, (1), (6));
                            VM_PUSH_STRUCT(game_script_vm, nd_->promo_arg);
                            game_script_vm->f4d05e0(unit_level_range_proc, LOM_GPAY(unit_level_range_proc_payload));
                            int rank = 0, extra = 0;
                            vm = game_script_vm;
                            ScriptValue v2 = vm->pop();
                            if (script_value_decode(&v2, &rank, &fx, &ff) == 0)
                                vm->throw_error(0xe);
                            vm = game_script_vm;
                            ScriptValue v3 = vm->pop();
                            if (script_value_decode(&v3, &extra, &fx, &ff) == 0)
                                vm->throw_error(0xe);
                            ((PrSlot *)&stationed_army()->slots[k])->unit_slot_release();
                            *(PrSlot *)&stationed_army()->slots[k] = ns;
                            ((PrSlot *)&stationed_army()->slots[k])->val = (rank + 5) << 8;
                            ns.f18 = 0;
                            ns.f1c = 0;
                            ns.f14 = 0;
                            if (generic_event_proc != 0) {
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (LOM_UNSHIFTED("src/eng/447b00_bldg_tu_447b00.cpp:168: rd: access through a polymorphic slot"), (stationed_army()->id)));
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (k));
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (3));
                                game_script_vm->f4d09a0(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                                vm = game_script_vm;
                                ScriptValue t = vm_pop_raise(vm);
                                int r;
                                if (script_value_decode(&t, &r, &fx, &ff) == 0)
                                    vm->raise_error(0xe);
                            }
                            if ((unsigned)strlen(old) > 1) {
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (-1));
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (-1));
                                LOM_PUSH_INT_RAISE(game_script_vm, (1), (0xe));
                                game_script_vm->f4d09a0(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                                vm = game_script_vm;
                                ScriptValue t = vm->pop();
                                char *title;
                                if (vmc_41da00(vm) != 0) {
                                    title = 0;
                                } else if ((char)t.tag != 8) {
                                    vm->raise_error(0xe);
                                    title = 0;
                                } else {
                                    title = LOM_SVS(char *, t);
                                }
                                char buf[32];
                                if (title != 0)
                                    c3_sprintf(buf, g_556858, title, old);
                                else
                                    c3_sprintf(buf, g_556850, old);
                                buf[0x1e] = 0;
                                strcpy(((PrSlot *)&stationed_army()->slots[k])->name, buf);
                            }
                        }
                    }
                }
                ((PrSlot *)&stationed_army()->slots[k])->unit_set_special_effect(2, 1);
            }
        }
        ((PrSlot *)&stationed_army()->slots[k])->xp = 0;
        stationed_army()->vslot11();
    }
}
