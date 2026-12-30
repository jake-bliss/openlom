#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct G5GsAU : GameState { int player_mark_end_turn_pending(int pl); };
int G5GsAU::player_mark_end_turn_pending(int pl)
{
    int cur = *(int *)((char *)this + (166400));
#ifdef __LP64__
    lom_dbg_tn("Zmark", pl, cur, 0, 0);
#endif
    if (pl != cur)
        return 0;
    char *p = (pl >= 0 && pl < 16) ? (char *)this + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256) : 0;
    if (p == 0)
        return 0;
    *(unsigned *)(p + (5920)) |= 0x10000;
    return 1;
}
