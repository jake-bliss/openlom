#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_G8Tn.h"
struct G5PlC : G8Tn { };
struct G5Res2 { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); void f52cef0(int a, int b) __asm__("__ZN4D2Gn10sel_playerEii"); };
struct G5GsE : GameState { void net_set_ready_482a20(int pl, int v, int fl); };
void G5GsE::net_set_ready_482a20(int pl, int v, int fl)
{
    G5PlC *p = (pl >= 0 && pl < 16) ? (G5PlC *)((char *)this + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256)) : 0;
    p->player_set_controller(v);
    if (g_5a7d90[local_player_record_index].f0 == pl) {
        int n;
        if (network_session != 0)
            n = network_session->net_local_computer_id();
        else
            n = 1;
        if (n != v && fl != 0) {
            if (((G5Res2 *)&g_res)->f48a400() != 0)
                ((G5Res2 *)&g_res)->f52cef0(*(int *)((char *)this + (166400)), 1);
        }
    }
}
