#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Win::dialog_contains_child(unsigned id)
{
    int i;
    for (i = 0; i < (((lom_win *)(this))->f50); i++) {
        unsigned c = LOM_UR_ID((((lom_win *)(this))->f4c) + i * LOM_URSZ);
        if (c == id)
            return 1;
        G6Win *w = (G6Win *)((G5ResY *)&g_res)->f5005f0(c);
        if (w != 0 && w->dialog_contains_child(id) != 0)
            return 1;
    }
    return 0;
}
