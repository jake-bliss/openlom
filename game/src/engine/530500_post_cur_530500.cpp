#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
int __cdecl g12_530500()
{
    int i = local_player_record_index;
    G12Cb *c = (G12Cb *)&g_5aa12c;
    c->sel_post_packet_55(*LOM_I2P(int *, LOM_P2I(&g_5a7d90) + i * 0x400));
    return 1;
}
