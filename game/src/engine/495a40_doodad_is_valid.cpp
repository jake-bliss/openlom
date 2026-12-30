#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Pl4::doodad_is_valid()
{
    if (a != 0 && a->a0 != 0 && b >= 0 && c >= 0 && b + d <= a->w && c + e <= a->h && d >= 0 && e >= 0)
        return 1;
    return 0;
}
#ifdef __LP64__
extern "C" int lom_pl4_hit(const void *q, int dx, int dy)
{
    const G6Pl4 *p = (const G6Pl4 *)q;
    const G6Pl *s = p->a;
    if (!(-1 < dx && -1 < dy && dx < p->d && dy < p->e))
        return 1;
    if ((s->flags & 4) == 0)
        return *(char *)((p->c + dy) * s->pitch + p->b + dx + s->a0) != 0;
    return *(short *)(s->a0 + ((p->c + dy) * (s->pitch >> 1) + p->b + dx) * 2) != 0;
}
#endif
