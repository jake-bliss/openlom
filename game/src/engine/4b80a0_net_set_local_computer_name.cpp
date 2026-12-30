#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8N::net_set_local_computer_name(const char *s, int f)
{
    if (G2C(int, 228) != 0 && f == 0)
        return 0;
    strncpy((char *)this + (276), s, 0x17);
    G2C(char, 299) = 0;
    return 1;
}
