#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8N::f4b7b90(int i)
{
    strncpy((char *)this + (240), net_game_name_at(i), 0x1d);
    G2C(char, 269) = 0;
}
