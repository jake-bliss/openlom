#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Gst::player_apply_set_name(int *p)
{
    int i = *p;
    char *t;
    if (i >= 0 && i < 16)
        t = (char *)this + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256);
    else
        t = 0;
    if (t == 0)
        return 0;
    strncpy(t + (128), (char *)((LOM_UNSHIFTED("src/eng/4c0400_player_apply_set_name.cpp:12: +: object of unknown layout"), p + 1)), 0x1e);
    t[(158)] = 0;
    return 1;
}
