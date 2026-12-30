#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsAQ : GameState { int reserved_int_set(int v, int i); };
int G5GsAQ::reserved_int_set(int v, int i)
{
    if (i >= 0 && i < 0x32) {
        slots[i] = v;
        return 1;
    }
    return 0;
}
