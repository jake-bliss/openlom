#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char net_multiplayer_flag[];
int G8Tn::player_set_leader_unit_type(int i)
{
    char *e;
    if (*(int *)&net_multiplayer_flag != 0 && i < 0) {
        G2C(int, 5888) = i;
        return 1;
    }
    if (i >= 0 && i < g_5cd2f0 && g_5cd2f4 != 0)
        e = g_5cd2f4 + ((lom_ix(i * 1000) - 0) / 1000 * 1104 + 0);
    else
        e = 0;
    if (e == 0)
        return 0;
    G2C(int, 5888) = i;
    G2C(int, 5884) = lom_cld ( 8 , & ( *(int *)(e + ( 64 ) ) ));
    G2C(int, 5880) = lom_cld ( 8 , & ( *(int *)(e + ( 56 ) ) ));
    G2C(int, 5876) = lom_cld ( 8 , & ( *(int *)(e + ( 48 ) ) ));
    return 1;
}
