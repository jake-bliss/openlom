#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
G8Pa *G8Pa::ptr_array_ctor()
{
    lom_cst(8, &(cap),  (0));
    lom_cst(8, &(cnt),  (0));
    data = 0;
    return this;
}
