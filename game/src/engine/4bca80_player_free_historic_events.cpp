#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
struct TnLnk {
    int w[8];
    TnLnk *next;
};
extern char g_5844c8[];
void G8Tn::player_free_historic_events()
{LOM_UNSHIFTED("src/eng/4bcbd0_player_load.cpp: view unknown step: A:__ZN4G8Tn27player_free_historic_eventsEv:t + 0x0 as T:G11Hd@src/eng/50a230_treaty_load.cpp"); LOM_UNSHIFTED("src/eng/4bcbd0_player_load.cpp: view unknown step: A:__ZN4G8Tn27player_free_historic_eventsEv:t + 0x0 as V:__ZN4D4Tn11player_loadEPv:q:86262@src/eng/4bcbd0_player_load.cpp");
    lom_iptr p = G2C(lom_iptr, 3432);
    while (p != 0) {
        lom_iptr next = (lom_iptr)((TnLnk *)p)->next;
        if (p == *(lom_iptr *)&g_5844c8)
            *(lom_iptr *)&g_5844c8 = 0;
        if (p != 0) {
            ((G8It *)p)->f51bc30();
            f53385e((void *)p, eng_dbg_file, 0x3eb, 0);
        }
        p = next;
    }
    G2C(lom_iptr, 3432) = 0;
}
