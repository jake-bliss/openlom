#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsAR : GameState { int reserved_int_get(int i); };
int G5GsAR::reserved_int_get(int i)
{
    if (i >= 0 && i < 0x32)
        return slots[i];
    return -1;
}
