#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6O_INFO(o) ((unsigned char *)((G6ImpEnt *)(o)->h)->raw)
#else
#define G6O_INFO(o) ((o)->h->flags)
#endif
G6Pl::G6Pl(G6Dds *s, G6O2 *o, G6O3 *c)
{
    surface_memory_bytes += 0x20;
    surface_clear_fields();
    surface_lock(s, lom_cld(8, &(o->f11c)));
    if (*G6O_INFO(o) & 0x33)
        lom_cst(8, &(pitch),  (((G6Fr *)c)->w));
}
