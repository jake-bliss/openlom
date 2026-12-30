#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
extern char player_table[];
int G5Gs::turn_end_for_player(int pl)
{
    g_585408.sound_stop_all_channels();
    if (pl != *(int *)((char *)this + (166400))) {
        OutputDebugStringA("EndTurn by wrong player\r\n");
        return 0;
    }
    switch (g_rec_5a8078[local_player_record_index].state) {
    case 2:
    case 5:
    case 6: {
        G5Pl *r = (pl < 0 || pl >= 16) ? 0 : (G5Pl *)((char *)&player_table + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0));
        if (r)
            r->f508090();
        return f481290();
    }
    case 3:
    case 4:
        return f481510();
    }
    return 0;
}
