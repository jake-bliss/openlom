#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7E30::mount_type_release_imps()
{
#ifdef __LP64__
    G7S12 *g = (G7S12 *)this;
    f4b0dc0((int *)&g->a18, &g->a24);
    f4b0dc0((int *)&g->a1c, &g->a28);
    f4b0dc0((int *)&g->a20, &g->a2c);
#else
    f4b0dc0((int *)((char *)this + 0x18), (int *)((char *)this + 0x24));
    f4b0dc0((int *)((char *)this + 0x1c), (int *)((char *)this + 0x28));
    f4b0dc0((int *)((char *)this + 0x20), (int *)((char *)this + 0x2c));
#endif
}
