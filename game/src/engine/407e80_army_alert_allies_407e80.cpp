#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern Entity *attack_target_entity;
struct ArmyH : ArmyA {
    void army_alert_allies_407e80();
};
void ArmyH::army_alert_allies_407e80()
{
    int buf[30];
    int n2;
    if (attack_target_entity != 0 && attack_target_entity->army().f74 == id && attack_target_entity->army().f78 != 0) {
        int n = ((ArmyUnit *)this)->army_collect_group_407d90(buf);
        if (n > 0) {
            int *p = buf;
            do {
                Entity *e = g_state.find(*p, 0);
                if (e != 0) {
                    lom_cst(8, &(e->army().f68),  (0x15));
                    lom_cst(8, &(e->army().f6c),  (lom_cld(8, &(attack_target_entity->id))));
                    lom_cst(8, &(e->army().f70),  (-1));
                    e->army().f78 &= ~3;
                    lom_cst(8, &(e->army().f7c),  (0));
                }
                p++;
                n--;
            } while (n != 0);
        }
        return;
    }
    int hi = g_state.map.table.max_used;
    for (int i = g_state.map.table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && ((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0 &&
            e->army().f74 == id && e->army().f78 != 0) {
            n2 = ((ArmyUnit *)this)->army_collect_group_407d90(buf);
            if (n2 > 0) {
                int *p = buf;
                do {
                    Entity *f = g_state.find(*p, 0);
                    if (f != 0) {
                        lom_cst(8, &(f->army().f68),  (0x15));
                        lom_cst(8, &(f->army().f6c),  (lom_cld(8, &(e->id))));
                        lom_cst(8, &(f->army().f70),  (-1));
                        f->army().f78 &= ~3;
                        lom_cst(8, &(f->army().f7c),  (0));
                    }
                    p++;
                    n2--;
                } while (n2 != 0);
            }
            return;
        }
    }
}
