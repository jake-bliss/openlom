#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Tri::mount_sprites_free()
{
    if (a) {
        a->d(1);
        a = 0;
    }
    if (b) {
        b->d(1);
        b = 0;
    }
    if (c) {
        c->d(1);
        c = 0;
    }
}
