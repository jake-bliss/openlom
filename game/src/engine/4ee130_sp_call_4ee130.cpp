#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
#ifndef PF
#define PF(p, T, o) (*(T *)((char *)(p) + LOM_PFOFF(p, T, o)))
#endif
#define LOM_MASK PF(this, int, 0x54)
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_MASK f54
#define LOM_RT void
#define LOM_RETURN
#endif
LOM_RT G9Sp::f4ee130(int a)
{
    return ((G9Ct *)map_get())->f4ede30(a, PF(this, int, 168));
}
