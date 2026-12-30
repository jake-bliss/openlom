#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
void G8Ev::f4ba940()
{
    if (G2C(int, 40) != 0)
        ((G8Q6 *)&map_entity_table)->f4fbe20();
    G2C(int, 24) = 0;
}
