#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lt::ui_selection_box_height()
{
    G6Pl4 *p = imp_table.graphic_get_doodad(a0);
    if (p)
        return p->e;
    return 0;
}
