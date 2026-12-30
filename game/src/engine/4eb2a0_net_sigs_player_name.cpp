#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ni::net_sigs_player_name(char *dst, unsigned n, int id)
{
    char buf[512];
    if (p54(buf, id) != 0) {
        strncpy(dst, buf, n);
        return 1;
    }
    return 0;
}
