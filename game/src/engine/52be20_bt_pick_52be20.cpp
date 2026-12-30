#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D2Un2 : ArmyUnit {
    void *f431160(int z) __asm__("__ZN16G2aSlotArr43116027ui_find_first_active_431160Ei");
};
struct D2Bq : G12Bt {
    D2Un2 *bt_pick();
};
D2Un2 *D2Bq::bt_pick()
{
    struct { int q0; int n; int cnt[1000]; } T;
    int i;
    int j;
    int best;
    int *p;
    int *q;
    int *cnt = T.cnt;
    int &n = T.n;
    D2Un2 *u;
    int m;
    n = g_5cd2ec.cnt;
    if (0 < g_5cd2ec.cnt) {
        p = cnt;
        for (i = g_5cd2ec.cnt; i != 0; i--) {
            *p = -1;
            p++;
        }
    }
    i = 0;
    q = (int *)((char *)this + 0x18);
    p = q;
    do {
        u = (D2Un2 *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
        if (u != 0 && u->owner == g_5a7d90[local_player_record_index].f0) {
            if (u->f431160(0) != 0)
                return u;
            m = lom_cld(8, &(u->slots[u->f50].w[0]));
            cnt[m] = cnt[m] + 1;
        }
        i++;
        p += 3;
    } while (i < 0x1e);
    j = 1;
    u = 0;
    n = n - 1;
    best = 0;
    if (1 < n) {
        p = cnt;
        do {
            p++;
            if (cnt[0] < *p) {
                best = j;
                cnt[0] = *p;
            }
            j++;
        } while (j < n);
    }
    i = 0;
    if (0 < n) {
        do {
            u = (D2Un2 *)((G12Cb *)&g_5aa12c)->f482ac0(*q, 0);
            if (u != 0 && u->owner == g_5a7d90[local_player_record_index].f0 && u->slots[u->f50].w[0] == best)
                return u;
            i++;
            q += 3;
        } while (i < n);
    }
    return u;
}
