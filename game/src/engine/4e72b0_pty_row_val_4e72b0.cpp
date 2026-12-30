#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
extern int g_5846a0, g_5846b4, g_5846c8;
int __stdcall f4e72b0(int key)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (g_584690[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785232 + lom_ix(i) * 4) - 5817784) / 4)] == key) {
            if (i <= 4)
                return g_5846a0;
            if (i >= 10)
                return g_5846c8;
            return g_5846b4;
        }
    }
    return -1;
}
