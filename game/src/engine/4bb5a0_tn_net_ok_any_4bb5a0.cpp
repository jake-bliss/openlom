#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_5aa784[];
extern char g_5aa788[];
int G8Tn::f4bb5a0()
{
    if (player_is_local() != 0)
        return 1;
    if ((G2C(unsigned, 5920) & 2) != 0 && (G2C(unsigned, 5920) & 0x18) != 0) {
        G8Tn *x;
        int a = *(int *)&g_5aa784;
        if (a < 0 || a >= 16)
            x = 0;
        else
            x = (G8Tn *)&((G8Pl *)&player_table)[a];
        G8Tn *y;
        int b = *(int *)&g_5aa788;
        if (b < 0 || b >= 16)
            y = 0;
        else
            y = (G8Tn *)&((G8Pl *)&player_table)[b];
        if (((*(unsigned char *)((char *)x + (5920))) & 2) != 0 && ((*(unsigned char *)((char *)y + (5920))) & 2) != 0)
            return x->player_is_local() != 0;
        if (x->player_is_local() == 0 && y->player_is_local() == 0)
            return 0;
        return 1;
    }
    return 0;
}
