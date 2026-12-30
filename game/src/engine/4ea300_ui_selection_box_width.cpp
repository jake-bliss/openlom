#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lt::ui_selection_box_width()
{
    G6Pl4 *p = imp_table.graphic_get_doodad(a0);
    if (p)
        return p->d;
    return 0;
}
