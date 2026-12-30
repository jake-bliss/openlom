#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Rec44 {
    int p0[3];
    int f0c, f10, f14, f18;
};
struct Gen44 {
    Rec44 *get(int a, int b, int c) __asm__("__ZN8Rec20Arr26building_requirements_findEiii");
};
extern Gen44 g_5cd31c;
struct __attribute__((aligned(8))) T44ede0 {
    char p[0x80];
    char lom_gap_0[72]; int f80;
    char q[0xe0 - 0x84];
    char lom_gap_1[32]; int fe0;
    int city_check_building_cost(Rec44 **out, int a, int c, int pl);
};
int T44ede0::city_check_building_cost(Rec44 **out, int a, int c, int pl)
{
    Player *p = (pl >= 0 && pl < 16) ? &g_state.players[pl] : 0;
    Rec44 *r = g_5cd31c.get(a, f80, c);
    *out = r;
    if (!r)
        return 0;
    if (r->f0c > (fe0 << 8))
        return 0;
    if (r->f10 > *(int *)(p->b + (3392)))
        return 0;
    if (r->f14 > *(int *)(p->b + (3400)))
        return 0;
    return r->f18 <= *(int *)(p->b + (3404));
}
