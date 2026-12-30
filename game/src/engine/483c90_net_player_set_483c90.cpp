#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5PlD { void player_set_leader_unit_type(int v) __asm__("__ZN4G8Tn27player_set_leader_unit_typeEi"); };
struct G5GsJ : GameState { void net_player_set_483c90(int pl, int v); };
void G5GsJ::net_player_set_483c90(int pl, int v)
{
    G5PlD *p = (pl >= 0 && pl < 16) ? (G5PlD *)((char *)this + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256)) : 0;
    if (p != 0)
        p->player_set_leader_unit_type(v);
}
