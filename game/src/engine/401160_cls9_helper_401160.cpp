#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) Prm401160 {
    char p00[LOM_SZ(0x50, 148)];
    int f50;
    int f54;
    char p58[4];
    int f5c;
    int f60;
    char p64[0x10];
    int f74;
    int f78;
    char p7c[8];
    int f84;
};
struct Sub401160 {
    void f40a9d0(void *me, ArmyUnit *o) __asm__("__lom_abi_770cf89b85");
};
struct __attribute__((aligned(8))) T401160 {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[4];
    char lom_gap_2[4]; unsigned f30;
    void f41dbd0(int, int, int) __asm__("__ZN4Self14army_tu_41dbd0Eiii");
    void f41dc10(int) __asm__("__ZN4Self14army_tu_41dc10Ei");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void f421590() __asm__("__ZN4Self14army_tu_421590Ev");
    int f40a9a0() __asm__("__ZN5ArmyH18cls9_helper_40a9a0Ev");
#ifdef __LP64__
    void cls9_helper_401160(void *lom_a);
#else
    void cls9_helper_401160(unsigned a);
#endif
};
extern GameScript *game_script_vm;
extern int g_5a7d54, g_5a7d58;
extern Prm401160 *g_583ac0;
extern T401160 *attacking_entity;
extern ArmyUnit *attack_target_entity;
extern int spell_cast_data[30];
#ifdef __LP64__
void T401160::cls9_helper_401160(void *lom_a)
{
    int a;
    Prm401160 *p = (Prm401160 *)lom_a;
#else
void T401160::cls9_helper_401160(unsigned a)
{
    Prm401160 *p = (Prm401160 *)a;
#endif
    if (p->f78 >= 0) {
        f41dbd0(p->f78, p->f74, -1);
        f41dc10(1);
    }
    if (g_5a7d54 == 0)
        return;
    g_583ac0 = p;
    ArmyUnit *o = g_state.find_unit(p->f50, 0);
    if (p->f84 >= 0) {
        spell_cast_data[0] = -1;
        spell_cast_data[(2)] = -1;
        spell_cast_data[(4)] = -1;
        spell_cast_data[(6)] = -1;
        spell_cast_data[(8)] = -1;
        spell_cast_data[(10)] = -1;
        spell_cast_data[(12)] = -1;
        spell_cast_data[(14)] = -1;
        spell_cast_data[(16)] = -1;
        spell_cast_data[(18)] = -1;
        spell_cast_data[(20)] = -1;
        spell_cast_data[(22)] = -1;
        spell_cast_data[(24)] = -1;
        spell_cast_data[(26)] = -1;
        spell_cast_data[(28)] = -1;
        spell_cast_data[0] = p->f84;
        spell_cast_data[(18)] = p->f50;
        spell_cast_data[(20)] = p->f54;
        spell_cast_data[(6)] = p->f5c;
        spell_cast_data[(10)] = p->f60;
    }
    a = 0;
    attacking_entity = this;
    attack_target_entity = o;
    if ((f30 & 0x10000c00) == 0) {
        GameScript *vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, p->f50);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, f28);
        game_script_vm->exec_checked(g_5a7d54, LOM_GPAY(g_5a7d58), -1);
        vm = game_script_vm;
        ScriptValue sv = vm->pop_inline();
        int of;
        float ff;
        if (script_value_decode(&sv, (int *)&a, &of, &ff) == 0)
            vm->throw_error(0xe);
    }
    if (a != 0) {
        f421590();
        if (o != 0)
            o->f78 |= 2;
    } else
        f41efa0(6);
    if (o != 0)
        o->f78 |= 1;
    if (attacking_entity != 0)
        o->f78 |= 4;
    if ((~f30 & 0x100) != 0 && f40a9a0() != 0)
        ((Sub401160 *)((char *)this + (200)))->f40a9d0(this, attack_target_entity);
    g_583ac0 = 0;
    attack_target_entity = 0;
    attacking_entity = 0;
}
