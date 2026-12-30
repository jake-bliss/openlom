#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct __attribute__((aligned(8))) Cv4c0020 {
    char p00[0x80];
    char lom_gap_0[72]; int f80;
    char p84[0xd4 - 0x84];
    char lom_gap_1[20]; int fd4;
};
extern char map_entity_table[];
int G8Tn::player_highest_keep_level(int *o)
{LOM_UNSHIFTED("src/eng/4c0020_player_highest_keep_level.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:Cv4c0020@src/eng/4c0020_player_highest_keep_level.cpp");
    int best = -1;
    *o = -1;
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbe60(0, 3); e != 0; e = t->f4fbe60(e, 3)) {
        if (e->v15() == (*(int *)lom_pl_field(this, 0x15a8))) {
            int v = ((Cv4c0020 *)e)->fd4;
            if (best < v || (v == best && ((Cv4c0020 *)e)->f80 == (*(int *)lom_pl_field(this, 0x15b0)))) {
                *o = lom_cld(8, &(*(int *)((char *)e + (80))));
                best = v;
            }
        }
    }
    return best;
}
