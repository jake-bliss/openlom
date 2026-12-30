#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lt::ui_selection_box_mouse(int msg, int x, int y)
{
    n234 = ui_selection_box_hit_test(x, y);
    switch (msg) {
    case 0x200:
        if (n230 != 0)
            f4ea160(n220, n224, x, y);
        break;
    case 0x201:
        n220 = x;
        n224 = y;
        n230 = 1;
        f4ea160(x, y, x, y);
        break;
    case 0x202:
        f4ea160(n220, n224, x, y);
        n230 = 0;
        n228 = 0;
        break;
    }
    return 1;
}
