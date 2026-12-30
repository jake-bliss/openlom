#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
char *G8N::net_provider_name_at(int i)
{
    if (i >= 0 && i < G2C(int, 728))
        return (char *)this + i * 0x32 + (324);
    return 0;
}
