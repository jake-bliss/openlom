#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) T451d30 {
    char p[0x68];
    char lom_gap_0[72]; int f68;
    char q[0xe0 - 0x6c];
    char lom_gap_1[32]; int tab[9][0x11];
    void city_set_building_initiates(int a, int v);
char lom_gap_2[604]; };
void T451d30::city_set_building_initiates(int a, int v)
{
    if (tab[(((lom_ix(a) * 68 - 0) / 68 * 136 + 0) / 68)][0] != v) {
        lom_cst(8, &(tab[(((lom_ix(a) * 68 - 0) / 68 * 136 + 0) / 68)][0]),  (v));
        Player *pl = (f68 >= 0 && f68 < 16) ? &g_state.players[f68] : 0;
        unsigned *w = (unsigned *)(pl->b + (5920));
        *w = *w | 0x40;
        g_state.net_pop_unit2_4869d0(f68);
    }
}
