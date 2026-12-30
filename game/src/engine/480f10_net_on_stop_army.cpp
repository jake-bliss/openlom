#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
int G5Gs::net_on_stop_army(int *p)
{
    G5Army2 *e = (G5Army2 *)lookup_army(p[0], 0x2f);
    if (e == 0) {
        OutputDebugStringA("msg_StopArmy: no army\r\n");
        return 0;
    }
    e->f4176d0(0);
    return 1;
}
