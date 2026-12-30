#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ob::map_region_set_name(const char *p)
{
    if (s != 0)
        eng_dbg_free(s, eng_dbg_file, 0x3eb, 0);
    unsigned n = strlen(p) + 1;
    s = (char *)eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0);
    strcpy(s, p);
}
