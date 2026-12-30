#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/types/c_g7lv.h"
#include "../../include/lom/direct.h"
extern int g_5d1f24;
extern char message_format_buffer[];
extern const char g_55b230[];
extern void *g_584d54;
struct E2Net {
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
extern E2Net *network_session;
int __cdecl f48c420(unsigned n) __asm__("__Z18net_queue_has_typej");
struct E2Gs482020 : GameState {
    void turn_timer_update_and_banner();
    void f480060(int p) __asm__("__lom_abi_be04570807");
};
void E2Gs482020::turn_timer_update_and_banner()
{
    char *b = (char *)this;
    int dt = timeGetTime() - *(int *)(b + ( 32236 ));
    if (dt != 0) {
        *(int *)(b + (32236)) += dt;
        if (*(int *)(b + (32244)) != 0 || g_5d1f24 != 0)
            *(int *)(b + (32240)) += dt;
    }
    int d = ((G7Lv *)(b + (2116)))->net_options_turn_time_limit_ms();
    int el = *(int *)(b + (32240)) - *(int *)(b + (32236));
    unsigned secs = (unsigned)(d + el) / 1000;
    if (secs == 0) {
        int pi = *(int *)(b + (166400));
        char *pl = (pi < 0 || pi >= 16) ? 0 : b + (32256) + ((lom_ix(pi * 0x1d84) - 0) / 7556 * 8384 + 0);
        int want = *(int *)(pl + (5924));
        int host = network_session ? network_session->net_local_computer_id() : 1;
        if (want == host && f48c420(0x18) == 0) {
            g_res.run_4ffed0();
            f480060(*(int *)(b + (166400)));
        }
    }
    if (secs <= 0x1e && g_5a7d90[local_player_record_index].f0 == *(int *)(b + (166400))) {
        void *dc = GetDC(g_584d54);
        E2Rc r;
        r.left = 0x32;
        r.right = 300;
        r.top = 0x1e;
        r.bottom = 0x50;
        f53a090(message_format_buffer, g_55b230, secs);
        DrawTextA(dc, message_format_buffer, strlen(message_format_buffer), &r, 0);
    }
}
