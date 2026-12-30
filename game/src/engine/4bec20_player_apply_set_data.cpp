#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Gst::player_apply_set_data(int *p)
{
    int i = *p;
    G8Tn *t;
    if (i >= 0 && i < 16)
        t = (G8Tn *)&((G8Pl *)&player_table)[i];
    else
        t = 0;
    if (t != 0) {
        t->player_resource_set((LOM_UNSHIFTED("src/eng/4bec20_player_apply_set_data.cpp:11: []: object of unknown layout"), p[2]), (LOM_UNSHIFTED("src/eng/4bec20_player_apply_set_data.cpp:11: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/4bec20_player_apply_set_data.cpp:11: []: object of unknown layout"), p[3]));
        f4869d0(*p);
        return 1;
    }
    return 0;
}
