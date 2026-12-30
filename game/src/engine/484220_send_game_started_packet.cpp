#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5NetR { int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv"); };
void f4b69b0(void) __asm__("__Z9g7_4b69b0v");
struct G5GsR : GameState { int send_game_started_packet(); };
int G5GsR::send_game_started_packet()
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc70(0x52);
    unsigned v;
    if (network_session != 0)
        v = network_session->net_local_computer_id();
    else
        v = 1;
    m.w15 = v;
    ((G5PktSink *)&g_res)->f489b70(&m);
    int n;
    if (network_session != 0)
        n = ((G5NetR *)network_session)->net_count_active_computers();
    else
        n = 1;
    if (1 < n)
        f4b69b0();
    g_res.view_refresh(1, 0);
    g_res.win_redraw_all(1);
    turn_timer_start();
    return 1;
}
