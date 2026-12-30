#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
J1Rect J1Wnd471540::widget_get_rect()
{
    J1Rect rc;
    if (has) {
        rc.l = x;
        rc.t = y;
        rc.r = w + x - 1;
        rc.b = h + y - 1;
    } else {
        rc.l = 0;
        rc.r = -1;
        rc.t = 0;
        rc.b = -1;
    }
    return rc;
}
