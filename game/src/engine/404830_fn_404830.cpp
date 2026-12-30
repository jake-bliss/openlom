#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct __attribute__((aligned(8))) U : ArmyUnit {
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void f421590() __asm__("__ZN4Self14army_tu_421590Ev");
    int f40a9a0() __asm__("__ZN5ArmyH18cls9_helper_40a9a0Ev");
};
struct Sub68 {
    void f40a9d0(void *u, void *p) __asm__("__lom_abi_770cf89b85");
};
struct __attribute__((aligned(8))) Param {
    char p00[0x1c];
    char lom_gap_0[28]; int loc;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int id;
    char lom_gap_3[4]; char p2c[0x44 - 0x2c];
    char lom_gap_4[24]; int dir;
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_order.h"
struct __attribute__((aligned(8))) Self : ArmyOrder {
    void Self_go_404830(Param *p);
};
extern U *attacking_entity;
extern void *attack_target_entity;
struct MissObj;
extern MissObj *g_583ac0;
extern int g_5a7d4c;
extern int g_5a7d50;
extern GameScript *game_script_vm;
void Self::Self_go_404830(Param *p)
{
    int a = g_state.map.neighbours[p->dir + p->loc * 8];
    int cid = g_state.map.loc_find_id_of_class(a, 0);
    U *u = (U *)g_state.find(cid, 0);
    ScriptValue sv;
    int val;
    int r;
    if (u == 0)
        return;
    g_583ac0 = nullptr;
    attack_target_entity = p;
    attacking_entity = u;
    switch (kind) {
    case 1: case 2: case 3: case 7: case 8: case 9: case 10: case 11:
    case 12: case 13: case 14: case 15: case 16: case 17: case 21: case 48:
        if (g_5a7d4c != 0) {
            LOM_PUSH_FIELDS(game_script_vm, (1), p->id);
            LOM_PUSH_FIELDS(game_script_vm, (1), u->id);
            game_script_vm->exec_checked(g_5a7d4c, LOM_GPAY(g_5a7d50), -1);
            GameScript *vm = game_script_vm;
            LOM_POP_RAW(vm, sv.tag, val);
            switch (sv.tag & 0xff) {
            case 1:
                r = val;
                break;
            case 2:
                r = val >> 8;
                break;
            case 4:
                r = (int)*(float *)&val;
                break;
            default:
                vm->raise_error(14);
                r = 0;
            }
            if (r == 0)
                u->f41efa0(6);
            else {
                u->f421590();
                field_10 |= 2;
            }
            field_10 |= 1;
            u->f78 |= 4;
            if ((~u->flags & 0x100) != 0 && u->f40a9a0() != 0)
                ((Sub68 *)((char *)u + (200)))->f40a9d0(u, p);
        }
        break;
    default:
        ((ArmyUnit *)this)->army_helper_401730_2(p);
        break;
    case 6:
        lom_cst(8, &(u->f24),  (9));
        u->f34 |= 2;
        u->f41efa0(9);
        u->flags |= 0x800;
    }
    g_583ac0 = nullptr;
    attack_target_entity = 0;
    attacking_entity = 0;
}
