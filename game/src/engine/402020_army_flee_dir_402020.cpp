#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct TabB : EntityTable {
    Entity *next_of(Entity *prev, int cls) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern int g_dirs[8];
void __stdcall army_flee_dir_402020(Entity *a)
{
    int ok[8];
    int i;
    unsigned u;
    int k;
    for (i = 0; i < 8; i++) {
        int id = g_state.map.loc_find_id_of_class(g_state.map.neighbours[a->location * 8 + i], 0);
        Entity *e = g_state.find(id, 0);
        if (e == 0 || e->owner == a->owner || PF(e, int, 224) != a->id)
            ok[i] = 0;
        else
            ok[i] = 1;
    }
    for (k = 0; k < 8; k++) {
        u = (PF(a, int, 136) + g_dirs[k]) & 7;
        if (ok[u] != 0)
            break;
    }
    if (k >= 8) {
        Entity *m;
        for (m = ((TabB *)&g_state.map.table)->next_of(0, 9); m != 0; m = ((TabB *)&g_state.map.table)->next_of(m, 9)) {
            if (PF(m, int, 184) == a->id)
                ok[g_state.map.direction(a->location, m->location)] = 1;
        }
        for (k = 0; k < 8; k++) {
            u = (PF(a, int, 136) + g_dirs[k]) & 7;
            if (ok[u] != 0)
                break;
        }
        if (k >= 8)
            return;
    }
    ((Entity *)a)->army_tu_4193e0_2(u);
}
