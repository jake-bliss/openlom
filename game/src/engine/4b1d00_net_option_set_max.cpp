#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine_level.h"
int G7Lv::net_option_set_max(int idx, char v, int notify)
{
    char *p = net_option_at(idx);
    char old = p[2];
    p[2] = v;
    char m = p[0];
    if (v <= m)
        m = v;
    *p = m;
    if (v != old) {
        if (notify == 0)
            return 0;
        return ((G7GsB *)&g_state)->net_send_options_packet();
    }
    return ((int)p & ~0xff) | (unsigned char)old;
}
