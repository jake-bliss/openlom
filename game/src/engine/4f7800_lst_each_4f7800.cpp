#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern int current_player; extern long g_5ae950;
struct G10E1 : Entity {
    void f41b6d0() __asm__("__ZN8B10bArmy14army_tu_41b6d0Ev");
};
struct G10L1 : EntityTable {
    void lst_each_4f7800();
};
void G10L1::lst_each_4f7800()
{
    for (int i = first_dynamic; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0 && e->class_id == 0 && e->owner == current_player)
            static_cast<G10E1 *>(e)->f41b6d0();
    }
    g_5ae950 = 0;
}
