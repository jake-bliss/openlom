#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsAP : GameState { void reserved_ints_clear(); };
void G5GsAP::reserved_ints_clear()
{
    int *p = (int *)((char *)this + (168944));
    for (int i = 0x32; i != 0; i--) {
        *p = 0;
        p++;
    }
}
