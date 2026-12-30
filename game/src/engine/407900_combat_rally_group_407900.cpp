#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_g12sl.h"
extern GameState g_5aa12c;
extern EntityTable map_entity_table;
extern Map g_5ae958;
extern int map_entity_high_index;
extern float g_54d388;
struct __attribute__((aligned(8))) G1BT : ArmyUnit {
    int combat_rally_group_407900();
};
int G1BT::combat_rally_group_407900()
{
    int r = 0;
    if (g_5aa12c.f47c9e0_u(owner) == 0)
        return 0;
    if (((G12Sl *)fc4)->f525fc0() >= 0)
        return 0;
    int hi = map_entity_high_index;
    for (int i = 0; i <= hi; i++) {
        ArmyUnit *e = map_entity_table.get_army(i);
        if (e != 0 && e->class_id == 0 && e->owner == owner && e->f407d50() == 0 && e->f420620() == 0 && e->id != id && e->f5ac_u == f5ac_u && e->f68 == 1) {
            if (g_5ae958.euclid(e->location, location) <= g_54d388) {
                lom_cst(8, &(e->f68),  (2));
                lom_cst(8, &(e->f6c),  (lom_cld(8, &(f6c))));
                lom_cst(8, &(e->f70),  (lom_cld(8, &(f70))));
                lom_cst(8, &(e->f74),  (lom_cld(8, &(f74))));
                e->f78 &= 0xfc;
                lom_cst(8, &(e->f7c),  (0));
                r = 1;
            }
        }
    }
    return r;
}
