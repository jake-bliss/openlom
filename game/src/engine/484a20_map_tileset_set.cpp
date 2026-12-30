#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy, strlen)
struct G5GsW : GameState { int map_tileset_set(char *s); };
int G5GsW::map_tileset_set(char *s)
{
    if (s == 0)
        return 0;
    if ((unsigned)strlen(s) >= 0x104)
        return 0;
    strcpy((char *)this + (31024), s);
    if (g_rec_5a8078[local_player_record_index].state != 3)
        map.fn_4a4be0_2((char *)this + (31024));
    return 1;
}
