extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Cp::f4b2390(G7Blk *src)
{
    unsigned t = t5cc;
    blk = *src;
    game_script_vm->f4d05e0(t, LOM_GPAY(a5d0));
    return 1;
}
