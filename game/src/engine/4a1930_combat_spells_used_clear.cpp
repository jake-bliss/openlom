#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Tab::combat_spells_used_clear()
{
    for (int i = 0; i < 50; i++) {
        v[i] = -1;
        v[i + 50] = -1;
    }
}
