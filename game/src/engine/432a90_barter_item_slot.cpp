#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
G2aBItem *G2aBarter::barter_item_slot(int a, int side, int idx)
{
    if (idx < 0 || idx >= 7)
        return 0;
    int s = (side == 1) ? (f8 == a) : (f8 != a);
    return &it[s * 7 + idx];
}
