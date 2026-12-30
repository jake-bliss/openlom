#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g7lv.h"
extern char player_table[];
extern int current_player;
struct G5Sess { int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv"); };
struct G5Chk { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5Gs9 : GameState { int net_can_act_481f80(); };
int G5Gs9::net_can_act_481f80()
{
    int n;
    if (network_session != 0)
        n = ((G5Sess *)network_session)->net_count_active_computers();
    else
        n = 1;
    if (n > 1) {
        if (((G5Chk *)&g_res)->f48a400() == 1) {
            char a = *((G7Lv *)((char *)this + (2116)))->net_option_at(2);
            char *q = ((G7Lv *)((char *)this + (2116)))->net_option_at(2);
            if ((int)q[4] * (int)a != 4) {
                char *pl = (current_player >= 0 && current_player < 16) ? (char *)&player_table + ((lom_ix(current_player * 0x1d84) - 0) / 7556 * 8384 + 0) : 0;
                if ((pl[(5920)] & 2) == 0)
                    return 1;
            }
        }
    }
    return 0;
}
