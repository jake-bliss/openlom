#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
char *G8N::net_computer_name_at(int i)
{
    if (G2C(int, 272) < 2 && i == 0)
        return (char *)this + (276);
    if (i >= 0 && i < G2C(int, 272))
        return (char *)this + i * 0x25 + (24);
    return 0;
}
