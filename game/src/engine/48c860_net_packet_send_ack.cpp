#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g5pkf.h"
extern int g_583574;
#pragma pack(push, 1)
struct G5PktB {
    int w0;
    char c4, c5, c6, c7, c8;
    int w9, wd, w11;
    char tail[0x108 - 0x15];
};
#pragma pack(pop)
struct G5PkK : G5PkF {
    int *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv");
    int net_packet_send_ack();
};
int f48c7f0(void) __asm__("__Z21net_count_acks_48c7f0v");
int G5PkK::net_packet_send_ack()
{
    int *p = f48c2b0();
    char k;
    if (p != 0 && (k = *((char *)this + 4), k != '=') && *p != -2 && (g_583574 == 0 || k == '>' || *((char *)this + 7) != 2)) {
        int c;
        if (k == ':' && (c = f48c7f0(), c != 1))
            return 0;
        if (p[1] != 0) {
            unsigned b = network_session != 0 ? ((G5NetW *)network_session)->net_local_computer_id() : 1;
            unsigned bit = 1 << b;
            if ((p[1] & bit) != 0 && (*((char *)this + 4) != '>' || g_583574 != 0)) {
                p[1] = bit ^ p[1];
                net_tick_note_48c050();
                G5PktB m;
                ((G5PktInit *)&m)->f48cc70(0x3d);
                m.w9 = *p;
                m.wd = p[1];
                m.w11 = p[2];
                m.w0 = *(int *)this;
                m.c7 = *((char *)this + 7);
                ((G5PktSink *)&g_res)->f489b70(&m);
                return 1;
            }
        }
    }
    return 0;
}
