#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsX : GameState { void player_set_ready_flag(int a, int on); };
void G5GsX::player_set_ready_flag(int a, int on)
{
    char *p = (a >= 0 && a < 16) ? (char *)this + ((lom_ix(a * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256) : 0;
    if (p != 0) {
        if (on != 0)
            *(unsigned *)(p + (5920)) |= 2;
        else
            *(unsigned *)(p + (5920)) &= ~2u;
    }
}
