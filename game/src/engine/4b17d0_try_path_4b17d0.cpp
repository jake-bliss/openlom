#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::f4b17d0(G7En *e, int a2, int a3, int a4)
{
    char *buf = (char *)eng_dbg_alloc(loc_count, eng_dbg_file, 0x3fa, 0);
    if (buf == 0)
        return 0;
    memset(buf, 1, loc_count);
    map_path_build_cost_map(buf, e);
    int *res = (int *)((char *)this + (296));
    *res = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (e->f4208d0(a3, i) != a3)
            break;
    }
    if (i == 8) {
        eng_dbg_free(buf, eng_dbg_file, 0x3f6, 0);
        return 0;
    }
    int *r = (int *)((char *)this + (296));
    int ok = ((G7Pf *)((char *)this + (1080)))->f533370(e, a2, a3, lom_cld(8, &(*(int *)((char *)this + (304)))), buf, r, *(int *)((char *)this + (320)), 2);
    if (ok == 0)
        *r = 0;
    eng_dbg_free(buf, eng_dbg_file, 0x3f6, 0);
    return *r != 0;
}
