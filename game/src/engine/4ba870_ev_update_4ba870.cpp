#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_5a8078[];
void G8Ev::f4ba870()
{
    int g = local_player_record_index;
    if (((int *)&g_5a8078)[g * 0x100] != 3) {
        char *o = ((G8Q5 *)((char *)&g_5a7d90 + g * 0x400))->sel_find_current_army();
        if (o != 0 && *(int *)(o + (2184)) >= 0 && current_player == *(int *)((char *)&g_5a7d90 + local_player_record_index * 0x400)) {
            f4ba910((long)o);
            return;
        }
        f4ba940();
    }
}
