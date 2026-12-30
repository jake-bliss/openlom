#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char g_55b580[];
int __stdcall net_packet_type_length(int i)
{
#ifdef __LP64__
    if (i == 0x1b)
        return 15 * 8 + 0x15;
    if (i == 0x26)
        return 8 + 17 * 8 + 0x15;
    if (i == 0x44)
        return 0x11 + 15 * 8 + 0x15;
    if (i == 0x5a)
        return 14 * 8 + 0x15;
#endif
    return *LOM_I2P(int *, LOM_P2I(&g_55b580) + i * 8) + 0x15;
}
