#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) G3GGs {
    char p[0x6640];
    char lom_gap_0[12000]; unsigned f[0x761][16];
    unsigned players_active_mask();
char lom_gap_1[13456]; };
unsigned G3GGs::players_active_mask()
{
    unsigned m = 0;
    int i;
    unsigned *p;
    if (g_rec_5a8078[local_player_record_index].state != 3) {
        i = 0;
        p = &f[0][0];
        do {
            if ((*p & 1) != 0 && (*p & 2) == 0)
                m |= 1 << i;
            i++;
            p += (2096);
        } while (i < 16);
        return m;
    }
    i = 0;
    p = &f[0][0];
    do {
        if ((*p & 0x18) != 0 && (*p & 2) == 0)
            m |= 1 << i;
        i++;
        p += (2096);
    } while (i < 16);
    return m;
}
