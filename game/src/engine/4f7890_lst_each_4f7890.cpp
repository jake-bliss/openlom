#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int current_player;
struct G10E3 : Entity {
    char pad4c[4]; int k4c;
};
struct G10L3 : EntityTable {
    void lst_each_4f7890();
};
void G10L3::lst_each_4f7890()
{
    for (int i = first_dynamic; i <= max_used; i++) {
        G10E3 *e = (G10E3 *)slots[i];
        if (e != 0 && e->class_id == 2) {
            e->building_get_info();
            int g = current_player;
            if (e->k4c == g)
                e->go();
        }
    }
}
