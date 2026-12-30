#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ni::net_sigs_connection_status()
{
    int r = 1;
    if (h24 != 0 && i4 != 0) {
        if (p40 != 0) {
            if (p40() == -1) {
                i4 = r = 0;
                return r;
            }
            i4 = r;
        }
        return r;
    }
    return 0;
}
