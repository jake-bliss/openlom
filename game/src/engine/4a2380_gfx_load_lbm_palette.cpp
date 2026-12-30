#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
int __cdecl lbm_extract_palette(const unsigned char *data, int size, unsigned char *pal);
#endif
int __cdecl gfx_load_lbm_palette(const char *name, lom_iptr arg)
{
    G7Rd rd(name, 0, 0, 0, 1);
    if (rd.h == 0)
        return 0;
#ifdef __LP64__
    return lbm_extract_palette((const unsigned char *)rd.h, *(int *)((char *)&rd + (16)), (unsigned char *)arg);
#else
    return lbm_extract_palette(rd.h, rd.buf, arg);
#endif
}
