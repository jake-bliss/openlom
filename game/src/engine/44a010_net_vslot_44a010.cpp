#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
int G2cNet::m44a010(unsigned x)
{
    if (x < 4)
        return x + 1;
    return net_find_computer_slot(x);
}
