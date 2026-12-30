#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ni::net_sigs_poll_connect_status()
{
    int r = 0;
    if (h24 != 0 && i4 != 0) {
        if (p40 != 0) {
            if (p40() == 1) {
                r = 1;
                i0 = r;
            } else if (i0 != 0) {
                i0 = 0;
            }
        }
        return r;
    }
    return 0;
}
