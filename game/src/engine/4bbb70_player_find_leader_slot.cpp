#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
extern char map_entity_table[];
struct E2Gs4bbb70 : GameState {
    E2En *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
};
struct __attribute__((aligned(8))) E2Tn4bbb70 {
    char p[0x15a8];
    char lom_gap_0[328]; int f15a8;
    char q[0x15b4 - 0x15ac];
    int f15b4; int  f15b8; int  f15bc;
    void player_find_leader_slot(int *a, int *b);
};
void E2Tn4bbb70::player_find_leader_slot(int *a, int *b)
{
    E2En *e = ((E2Gs4bbb70 *)&g_state)->f485080(f15bc, 0x2f);
    if (e != 0) {
        for (int i = 0; i < e->n; i++) {
            if (e->sl[i].unit_is_leader() && e->v15() == f15a8) {
                *a = lom_cld(8, &(e->id));
                *b = i;
                f15b4 = e->sl[i].f525fc0();
                f15b8 = lom_cld(8, &(e->sl[i].first));
                return;
            }
        }
    }
    e = ((E2Tab *)&map_entity_table)->f4fbed0(0);
    while (e != 0) {
        if (e->v15() == f15a8) {
            for (int i = 0; i < e->n; i++) {
                if (e->sl[i].unit_is_leader()) {
                    *a = lom_cld(8, &(e->id));
                    *b = i;
                    f15bc = *a;
                    f15b4 = e->sl[i].f525fc0();
                    f15b8 = lom_cld(8, &(e->sl[i].first));
                    return;
                }
            }
        }
        e = ((E2Tab *)&map_entity_table)->f4fbed0(e);
    }
    *a = -1;
    *b = -1;
}
