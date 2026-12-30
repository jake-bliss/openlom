#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Pl4::doodad_clamp_rect()
{
    G6Pl *s = a;
    if (s == 0)
        return;
    if (b < 0) {
        d += b;
        if (d < 0)
            d = 0;
        b = 0;
    }
    if (c < 0) {
        e += c;
        if (e < 0)
            e = 0;
        c = 0;
    }
    if (b + d > s->w)
        d = s->w - b;
    if (c + e > s->h)
        e = s->h - c;
}
