#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char net_default_options_single[];
extern char net_default_options_multiplayer[];
void G7Lv2::net_options_load_defaults(int a)
{
    char *src;
    if (a != 0 || net_multiplayer_flag != 0)
        src = (char *)&net_default_options_multiplayer;
    else
        src = (char *)&net_default_options_single;
    char i = 0;
    do {
        char *d = ((G7Lv *)this)->net_option_at(i);
        i++;
        char *s = src;
        src += 5;
        *(int *)d = *(int *)s;
        d[4] = s[4];
    } while (i < 10);
}
