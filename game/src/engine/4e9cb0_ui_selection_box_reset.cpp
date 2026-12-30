#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Lt::ui_selection_box_reset()
{
    a0 = -1;
    a4 = -1;
    a8 = -1;
    G9Rc *p = r;
    int n = 32;
    do {
        p->x8 = -1;
        p->xc = 0;
        p++;
        n--;
    } while (n != 0);
    n20c = 0;
    n210 = 0;
    n230 = 0;
    n228 = 0;
    n234 = -1;
    n22c = 1;
}
