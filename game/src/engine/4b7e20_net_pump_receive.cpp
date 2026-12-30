#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/net/turn_sync.h"
extern char net_packet_queue[], g_5cd358[];
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(long *, long);
#include "../../include/lom/direct.h"
#pragma pack(push, 1)
struct G8Pk {
    int vt;
    unsigned char kind;
    char p5[2];
    unsigned char b7;
    char p8[0x15 - 8];
    int w15, w19, w1d;
    char rest[0x110 - 0x21];
    G8Pk() __asm__("__lom_thisret___ZN4G7PI7f4b4450Ev");
    ~G8Pk() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    int f48cca0() __asm__("__ZN5G5PkN20net_packet_merge_ackEv");
};
#pragma pack(pop)
struct __attribute__((aligned(8))) G8Cq {
    char p[0xdc];
    char lom_gap_0[16]; int run;
    void f4b8ba0(G8Pk *m) __asm__("__ZN4D4Nt19net_receive_messageEPc");
    void net_pump_receive();
};
struct G8Z2 {
    void net_handle_checksum_packet(int *a) __asm__("__ZN2Cn26net_handle_checksum_packetEP3Msg");
};
struct G8Z3 {
    int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv");
};
struct G8Z4 {
    void ring_queue_push(G8Pk *m) __asm__("__ZN6G9Ring15ring_queue_pushEPv");
};
extern long net_pump_busy;
extern int g_583598[];
extern int g_583558, g_583ff4;
void G8Cq::net_pump_receive()
{
    G8Pk m;
    if (InterlockedExchange(&net_pump_busy, 1) == 0) {
        run = 1;
        do {
            f4b8ba0(&m);
            int v = m.w19;
            if (m.kind == 0x1f) {
                if (0 < m.w1d) {
                    g_state.net_xfer_start_482800((char *)&m.w15);
                    goto clr;
                }
            } else {
                if (m.kind == 0x50) {
                    g_583598[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5780888 + lom_ix(m.w15) * 4) - 5813152) / 4)] = m.w19;
                    unsigned t = *(unsigned *)((char *)&m + 7) & 0xff;
                    if (t == ((G8Z3 *)&g_584ae8)->f48a400())
                        g_583558 = v;
                } else if (m.kind == 0x5f) {
                    ((G8Z2 *)g_5cd358)->net_handle_checksum_packet(&m.w15);
                } else
                    goto skip;
            clr:
                m.kind = 0;
            }
        skip:
            if (m.kind != 0) {
                if (m.b7 == 2) {
                    if (g_state.chk_event_481e40_2(&m) == 0) {
                        if (m.kind == 0x3d)
                            m.f48cca0();
                        m.kind = 0;
                    }
                }
                if (m.kind != 0)
                    ((G8Z4 *)net_packet_queue)->ring_queue_push(&m);
            }
        } while (run != 0);
        InterlockedExchange(&net_pump_busy, 0);
    } else
        g_583ff4 = 1;
}
