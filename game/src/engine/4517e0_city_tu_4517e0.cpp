#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T4517e0 : Entity {
    int city_tu_4517e0();
};
int T4517e0::city_tu_4517e0()
{
    int r;
    for (int i = 0; i < 8; i++) {
        r = map_get()->loc_step(location, i, 0x80000);
        if (r != location)
            return r;
    }
    return -1;
}
