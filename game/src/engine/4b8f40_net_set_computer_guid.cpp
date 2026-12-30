#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Cn::net_set_computer_guid(int i, G8Q4 q)
{
    if (i >= 1 && i <= 4) {
        G8Q4 *p = (G8Q4 *)((char *)this + ((lom_ix((i + 0x4bc) * 16) - 19392) / 16 * 16 + 19400));
        *p = q;
        G2C(unsigned, 19480) |= 1 << (i - 1);
        return 1;
    }
    return 0;
}
