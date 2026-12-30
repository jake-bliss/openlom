#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7S12 *G7S12::mount_type_ctor()
{
    lom_cst(8, &(a0),  (0));
    lom_cst(8, &(a8),  (0));
    lom_cst(8, &(a10),  (0));
    lom_cst(8, &(a18),  (-1));
    lom_cst(8, &(a1c),  (-1));
    lom_cst(8, &(a20),  (-1));
    a24 = -1;
    a28 = -1;
    a2c = -1;
    return this;
}
