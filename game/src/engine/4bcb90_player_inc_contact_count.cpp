#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Tn::player_inc_contact_count(int i)
{
    char *e;
    if (i < 0 || i >= 16)
        e = 0;
    else
        e = (char *)this + ((lom_ix(i * 0x88) - 0) / 136 * 152 + 0) + (3440);
    if (e == 0)
        return 0;
    *(int *)(e + 0x14) = *(int *)(e + 0x14) + 1;
    return 1;
}
