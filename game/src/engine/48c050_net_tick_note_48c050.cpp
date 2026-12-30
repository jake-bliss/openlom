#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/net/net_ui.h"
extern int net_multiplayer_flag;
extern unsigned net_saved_frame, net_frame_bound, g_55b578, g_58357c, g_583540[];
struct G5ResR { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); void f4ffed0() __asm__("__ZN5G10Rp10run_4ffed0Ev"); };
struct G5PkG { unsigned *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); void net_tick_note_48c050(); };
void G5PkG::net_tick_note_48c050()
{
    unsigned *p = f48c2b0();
    if (p == 0)
        return;
    char k = *((char *)this + 4);
    if (k == '1') {
        if (net_multiplayer_flag != 0)
            ((G5ResR *)&g_res)->f4ffed0();
    } else if (k == '9') {
        ((G5ResR *)&g_res)->f4ffed0();
    }
    unsigned v = ((G5ResR *)&g_res)->f48a400();
    unsigned t;
    if (*((unsigned char *)this + 7) == v) {
        t = net_tick;
        if (net_multiplayer_flag != 0) {
            if (p[1] == 0)
                t = net_tick + 1;
            else
                t = net_tick + g_55b578;
        }
        unsigned u = *p;
        if (u != 0xfffffffe && t < u)
            t = u;
        if (t < net_frame_bound)
            net_frame_bound = t;
    } else {
        t = *p;
        if (*p < net_saved_frame)
            t = net_saved_frame;
    }
    if (net_multiplayer_flag != 0) {
        unsigned b = *((unsigned char *)this + 7);
        if (t <= g_583540[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5780800 + lom_ix(b) * 4) - 5813064) / 4)])
            t = g_583540[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5780800 + lom_ix(b) * 4) - 5813064) / 4)] + 1;
        g_583540[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5780800 + lom_ix(b) * 4) - 5813064) / 4)] = t;
    }
    *p = t;
    unsigned s = p[2];
    if (s <= (unsigned)net_tick) {
        if (s < (unsigned)net_tick && 3 < (unsigned)net_tick - s)
            g_58357c = ((unsigned)net_tick - s) * 2;
        return;
    }
    p[2] = net_tick;
}
