#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
struct G1AM66 : Map {
    void map_enum_player_armies(int owner, unsigned p4, int *p5, G1AVm *vm);
};
void G1AM66::map_enum_player_armies(int owner, unsigned p4, int *p5, G1AVm *vm)
{
    int hi = table.max_used;
    for (int i = table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && ((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0 && e->owner == owner) {
            G1AVm::G1AVmSv v;
            v.tag = 1;
            v.i = lom_cld(8, &(e->id));
            if (vm->sp != 0) {
                G1AVm::G1AVmSv *s = vm->stack;
                int n = vm->sp - 1;
                vm->sp = n;
                s[n] = v;
            } else {
                vm->err = 3;
                vm->f4d4550();
                vm->err = 0;
                vm->aux = 0;
            }
            vm->f4d05e0(p4, p5);
            int t = vm->w6c;
            vm->w6c = vm->w70;
            if (t != 0) return;
        }
    }
}
