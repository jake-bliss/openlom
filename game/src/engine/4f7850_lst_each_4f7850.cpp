#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern int current_player;
struct G10E2 : Entity {
    char p[0xa0 - 0x94];
    int k5c;
    void f4f0c20() __asm__("__ZN7C4f0c2017spell_effect_tickEv");
};
struct G10L2 : EntityTable {
    void lst_each_4f7850();
};
void G10L2::lst_each_4f7850()
{
    for (int i = first_dynamic; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0 && e->class_id == 4 && static_cast<G10E2 *>(e)->k5c == current_player)
            static_cast<G10E2 *>(e)->f4f0c20();
    }
}
