#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_583574;
struct G5PkJ { unsigned *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); unsigned net_packet_is_ready(); };
unsigned G5PkJ::net_packet_is_ready()
{
    unsigned *p = f48c2b0();
    if (p != 0 && *p != 0xfffffffe) {
        if (p[1] != 0)
            return 0;
        switch (*((unsigned char *)this + 4)) {
        case 0x3e:
            return g_583574;
        default:
            return *p <= (unsigned)net_tick;
        case 0x4c:
        case 0x51:
        case 0x52:
            return 1;
        }
    }
    return 1;
}
