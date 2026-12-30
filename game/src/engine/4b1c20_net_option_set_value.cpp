#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Lv::net_option_set_value(char a, char b, int c)
{
    char *p = net_option_at(a);
    char old = *p;
    *p = b;
    char m = p[2];
    if (b < p[2])
        m = b;
    *p = m;
    if (m <= p[1])
        m = p[1];
    *p = m;
    if (m != old && c != 0)
        ((G7GsB *)&g_state)->net_send_options_packet();
    if (a == 9 && b == 0) {
        G7Nw2 *n = (G7Nw2 *)network_session;
        int i;
        if (n == 0 || (i = n->f100) < 1)
            i = 1;
        for (; i < 16; i++) {
            if (((G7GsB *)&g_state)->f483c50(i) >= 0)
                ((G7GsB *)&g_state)->net_post_assign_leader_packet(i, -1);
        }
    }
}
