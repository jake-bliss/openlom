#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Cn::net_get_computer_guid(int i, int *o)
{
    if (i >= 1 && i <= 4) {
        if ((G2C(unsigned, 19480) & (1 << (i - 1))) == 0)
            return o[0] = o[1] = o[2] = o[3] = 0;
        int *p = (int *)((char *)this + ((lom_ix((i + 0x4bc) * 16) - 19392) / 16 * 16 + 19400));
        o[0] = p[0];
        o[1] = p[1];
        o[2] = p[2];
        o[3] = p[3];
        return 1;
    }
    return 0;
}
