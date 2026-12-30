#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Lv::net_option_set_min(int idx, char v, int notify)
{
#ifdef __LP64__
    { volatile char vv = v; v = vv; }
#endif
    char *p = net_option_at(idx);
    *(char *)&idx = p[1];
    p[1] = v;
    char m = p[0];
    if (m <= v)
        m = v;
    *p = m;
    if (v != *(char *)&idx && notify != 0)
        ((G7GsB *)&g_state)->net_send_options_packet();
}
