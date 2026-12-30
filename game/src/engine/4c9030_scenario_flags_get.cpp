#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Fl::scenario_flags_get(int i, unsigned *out)
{
    if (i >= 0 && i < 2) {
        *out = (fl & (1 << i)) != 0;
        return 1;
    }
    return 0;
}
