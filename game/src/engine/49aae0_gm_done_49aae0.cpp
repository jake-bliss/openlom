#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#if 0
extern char lom_pl_5836f8[];
#define g_5836f8 (*(G6Pl *)lom_pl_5836f8)
extern void *g_5d1f6c;
#define GM_NW (&g_5d1f6c)
#else
#define GM_NW ((char *)this + 0x4d484)
#endif
void G6Gm::f49aae0()
{
    f4f5410(((char *)this + (343776)));
    g_5836f8.surface_free();
}
