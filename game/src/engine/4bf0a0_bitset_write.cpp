#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Bs::bitset_write(void *fp)
{
    if (f539660(&cnt, 4, 1, fp) != 1)
        return 0;
    int w = (cnt + 0x1f) >> 5;
    if (0 < w) {
        if (f539660(data, w << 2, 1, fp) != 1)
            return 0;
    }
    return 1;
}
