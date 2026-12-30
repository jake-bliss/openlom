#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) R4526 {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[0x80 - 0x2c];
    char lom_gap_2[84]; int f80;
};
struct It4526 {
    R4526 *iter(R4526 *prev, int k) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern It4526 map_entity_table;
struct T4526a0 : Entity {
    void city_enum_child_buildings(GameScript *vm, int tag, lom_svpay pay);
};
void T4526a0::city_enum_child_buildings(GameScript *vm, int tag, lom_svpay pay)
{LOM_UNSHIFTED("src/eng/4526a0_city_enum_child_buildings.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:R4526@src/eng/4526a0_city_enum_child_buildings.cpp");
    for (R4526 *r = map_entity_table.iter(0, 2); r != 0; r = map_entity_table.iter(r, 2)) {
        if (r->f80 == id) {
            VM_PUSH_LOCALVAL(vm, 1, r->f28);
            ScriptValue v;
            v.tag = tag;
            LOM_SVW(v, pay);
            vm->exec_value_sv(v);
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                break;
        }
    }
}
