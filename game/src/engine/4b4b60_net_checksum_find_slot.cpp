#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
char *G7Sl2::net_checksum_find_slot(int id)
{
    int i = 0;
    char *q = (char *)this + (48);
    for (; i < 100; i++, q += 0xc0) {
        if (*(int *)q == id)
            return (char *)this + i * 0xc0 + (48);
    }
    return 0;
}
