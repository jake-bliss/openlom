#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
unsigned G9Fl::f4c9070(unsigned i)
{
    int r = scenario_flags_get(i, &i);
    return (r ? 0xFFFFFFFFu : 0u) & i;
}
