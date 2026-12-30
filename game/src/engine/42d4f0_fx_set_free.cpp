#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
void G1DImp::fx_set_free()
{
    if (o10 != 0) {
        lom_delete(o10);
        o10 = 0;
    }
    if (o14 != 0) {
        lom_delete(o14);
        o14 = 0;
    }
    if (o18 != 0) {
        lom_delete(o18);
        o18 = 0;
    }
    if (o1c != 0) {
        lom_delete(o1c);
        o1c = 0;
    }
    fx_set_stop_sound();
}
