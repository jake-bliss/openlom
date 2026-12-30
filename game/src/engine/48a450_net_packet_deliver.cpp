#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g5pkf.h"
extern int app_quit_flag;
struct G5GsAX : GameState { int net_packet_deliver(int *p); };
int G5GsAX::net_packet_deliver(int *p)
{
    int r = 0;
    if (*(unsigned char *)(p + 2) & 1) {
        char b = *((char *)p + 7);
        int u = net_game_role();
        if ((b & 0xff) == u) {
            r = ((G5PkF *)p)->net_packet_handle();
        } else if (*(char *)(p + 1) != 'P') {
            if (b == 1)
                r = ((G5PkF *)p)->net_packet_handle();
            else
                r = 0;
        }
    } else {
        r = ((G5PkF *)p)->net_packet_handle();
        if (app_quit_flag == 0)
            *((char *)this + (343697)) = *((char *)p + 5);
    }
    return r;
}
