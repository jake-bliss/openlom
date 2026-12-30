#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
extern char map_msg_straight_moves_exceeded[];
int G7Map::map_path_make_straight_moves(LOM_VPI u, int a, int b, char *buf, int *out)
{
    int n = 0;
    while (a != b) {
        int d = direction(a, b);
        buf[n] = (char)d;
        a = neighbours[d + a * 8];
        if (a != b && f4a83b0(a) != 0)
            return 0;
        n++;
        if (n >= *(int *)((char *)this + (320))) {
            OutputDebugStringA((const char *)&map_msg_straight_moves_exceeded);
            return 0;
        }
    }
    *out = n;
    return 1;
}
