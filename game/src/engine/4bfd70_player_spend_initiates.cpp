#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct P4bfd70 : Entity {
    char pad[0xe0 - 0x4c];
    char lom_gap_0[32]; int fe0;
};
struct It4bfd70 {
    P4bfd70 *iter(P4bfd70 *prev, int kind) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern It4bfd70 map_entity_table;
struct __attribute__((aligned(8))) T4bfd70 {
    char p[0x15a8];
    char lom_gap_0[328]; int f15a8;
    void player_spend_initiates(int *amt);
};
void T4bfd70::player_spend_initiates(int *amt)
{LOM_UNSHIFTED("src/eng/4bfd70_player_spend_initiates.cpp: view parted base: T:P4bfd70@src/eng/4bfd70_player_spend_initiates.cpp + 0x0 as T:Entity@src/eng/4bfd70_player_spend_initiates.cpp"); LOM_UNSHIFTED("src/eng/4bfd70_player_spend_initiates.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:P4bfd70@src/eng/4bfd70_player_spend_initiates.cpp");
    for (P4bfd70 *e = map_entity_table.iter(0, 3); e != 0; e = map_entity_table.iter(e, 3)) {
        if (LOM_LINKIDX(e->get_link()) == f15a8) {
            if (*amt > e->fe0) {
                *amt -= e->fe0;
                lom_cst(8, &(e->fe0),  (0));
            } else {
                e->fe0 -= *amt;
                *amt = 0;
                return;
            }
        }
    }
}
