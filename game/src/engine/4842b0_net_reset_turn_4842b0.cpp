#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5cd18c[];
extern int g_573428;
extern int g_5834f8;
void f46f360(void) __asm__("__Z13sigs_shutdownv");
struct G5Sub2 { void polymorph_table_clear() __asm__("__ZN5G12LC21polymorph_table_clearEv"); };
struct G5GsS : GameState { int net_reset_turn_4842b0(int *p); };
int G5GsS::net_reset_turn_4842b0(int *p)
{
    f46f360();
    *(int *)((char *)this + (32116)) = 0;
    *(int *)((char *)this + (32120)) = 0;
    *(int *)((char *)this + (32124)) = 0;
    *(int *)((char *)this + (32136)) = 0;
    g_5834f8 = 0;
    map.table.clear();
    ((G5Sub2 *)&g_5cd18c)->polymorph_table_clear();
    if (g_rec_5a8078[local_player_record_index].state != 1)
        g_res.scene_switch_5000f0(1);
    int same;
    if (network_session != 0) {
        int a = network_session->f390;
        int b = network_session->net_local_computer_id();
        same = a == b;
    } else {
        same = 1;
    }
    if (same) {
        g_573428 = *p;
        net_begin_turn_4843d0();
    }
    return 1;
}
