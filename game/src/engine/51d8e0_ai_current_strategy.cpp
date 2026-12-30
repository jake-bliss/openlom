#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sub {
    char pad[0x120];
char lom_gap_0[88]; };
struct __attribute__((aligned(8))) G11Tb {
    char pad[0x1c64];
    char lom_gap_0[740]; G11Sub sub;
};
extern G11Tb player_table[16];
extern int current_player;
G11Sub *ai_current_strategy()
{
    G11Tb *p = (current_player >= 0 && current_player < 16) ? &player_table[current_player] : 0;
    if (!p)
        return (G11Sub *)p;
    return &p->sub;
}
