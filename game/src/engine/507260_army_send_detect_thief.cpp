#include "../../include/lom/unit.h"
struct G11Ka {
    int f4c2330() __asm__("__ZN1S1fEv$0add5e03");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f4192c0() __asm__("__ZN5ArmyH22army_min_movement_leftEv");
    int f507200() __asm__("__ZN5G11Ja23army_slot_min_e8_507200Ev");
};
#pragma pack(push, 1)
struct G11Pk {
    char h0[4];
    char kind;
    char h5[0x15 - 5];
    int w15;
    char tail[0x108 - 0x19];
};
#pragma pack(pop)
struct G11PkInit {
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
struct G11PkSink {
    int f489b70(void *pkt) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
extern G11PkSink g_584ae8;
struct G11Kb {
    G11Ka *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    int army_send_detect_thief(int id);
};
int G11Kb::army_send_detect_thief(int id)
{
    G11Ka *a = f485080(id, 0x2f);
    if (a != 0 && a->f4c2330() > 0) {
        if (a->f420580() == 0) {
            int u = a->f4192c0();
            if (u < a->f507200() / 2)
                return 0;
        }
        G11Pk m;
        ((G11PkInit *)&m)->f48cc40();
        m.kind = 0x12;
        m.w15 = id;
        return g_584ae8.f489b70(&m);
    }
    return 0;
}
