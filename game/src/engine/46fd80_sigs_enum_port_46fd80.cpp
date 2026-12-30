#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
 
int g4ds_contains(const char *a, const char *b) __asm__("__Z13sigs_containsPKcS0_");
int __stdcall sigs_enum_port(int, const char *name, int)
{
    if (!g4ds_contains(name, " LPT1")
        && !g4ds_contains(name, " LPT2")
        && !g4ds_contains(name, " LPT3")
        && !g4ds_contains(name, " LPT4")
        && !g4ds_contains(name, " COM1")
        && !g4ds_contains(name, " COM2")
        && !g4ds_contains(name, " COM3")
        && !g4ds_contains(name, " COM4")) {
        if (network_session->checkport(g_58325c))
            modem_device_index = g_58325c;
    }
    g_58325c++;
    return 1;
}
