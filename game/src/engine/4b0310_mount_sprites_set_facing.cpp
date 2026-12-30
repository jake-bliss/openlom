#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Tr3b::mount_sprites_set_facing(int x)
{
    if (a)
        a->imp_player_set_heading(x);
    if (b)
        b->imp_player_set_heading(x);
    if (c)
        c->imp_player_set_heading(x);
}
