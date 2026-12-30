#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Fe {
    char p[0x28];
    int k28;
};
struct G10Ui {
    G10Fe *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
};
extern G10Ui g_5aa12c;
struct G10Ls : EntityTable {
    G10Fe *entity_table_next_army(G10Fe *from);
};
G10Fe *G10Ls::entity_table_next_army(G10Fe *from)
{
    if (slots != 0) {
        int i;
        if (from == 0)
            i = lom_cld(8, &(first_dynamic));
        else
            i = ((Entity *)from)->id + 1;
        while (i <= max_used) {
            G10Fe *e = g_5aa12c.f485080(i, 0x2f);
            if (e != 0) {
                lom_cst(8, &((*(int *)((char *)((Entity *)e) + (80)))),  (i));
                return e;
            }
            i++;
        }
    }
    return 0;
}
