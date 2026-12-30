#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy, strlen)
struct G5GsV : GameState { int combat_tileset_set(char *s); };
int G5GsV::combat_tileset_set(char *s)
{
    if (s == 0)
        return 0;
    if ((unsigned)strlen(s) >= 0x104)
        return 0;
    strcpy((char *)({ extern char combat_tileset_name[]; combat_tileset_name; }), s);
    if (g_rec_5a8078[local_player_record_index].state == 3)
        map.fn_4a4be0_2((char *)({ extern char combat_tileset_name[]; combat_tileset_name; }));
    return 1;
}
