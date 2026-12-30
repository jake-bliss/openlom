#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct __attribute__((aligned(8))) Cv4bfdf0 {
    char p00[0xe0];
    char lom_gap_0[104]; int fe0;
};
extern char map_entity_table[];
int G8Tn::player_sum_initiates()
{LOM_UNSHIFTED("src/eng/4bfdf0_player_sum_initiates.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:Cv4bfdf0@src/eng/4bfdf0_player_sum_initiates.cpp");
    int n = 0;
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbe60(0, 3); e != 0; e = t->f4fbe60(e, 3)) {
        if (e->v15() == G2C(int, 5872))
            n += ((Cv4bfdf0 *)e)->fe0;
    }
    return n;
}
