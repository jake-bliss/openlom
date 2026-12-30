#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Tr3b::mount_sprites_set_action(unsigned x)
{
    G7Fc *t = a;
    if (t) {
        if (x == 0 || x == 1)
            x = 2;
        if (t)
            t->imp_player_set_sequence(x);
    }
    if (b)
        b->imp_player_set_sequence(x);
    if (c)
        c->imp_player_set_sequence(x);
}
