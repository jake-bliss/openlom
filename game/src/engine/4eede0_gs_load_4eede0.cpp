#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/types/c_g9tmcall.h"
struct G9S5 { void f4f7120(void *fp, int a, int b) __asm__("__ZN7TableB96load_aEPvii"); void f4fd670() __asm__("__ZN5G10Lc30entity_table_remove_non_armiesEv"); };
struct G9GsAE : GameState { int gs_load_4eede0(char *name); };
int G9GsAE::gs_load_4eede0(char *name)
{
    void *fp = g_res.file_open_local_or_cd(name);
    if (fp == 0)
        return 0;
    *(int *)((char *)this + (29340)) = 0;
    *(int *)((char *)this + (29344)) = 0;
    *(int *)((char *)this + (29348)) = 0;
    *(int *)((char *)this + (29352)) = -1;
    ((G9S5 *)((char *)this + (29656)))->f4fd670();
    eng_fread(this, 4, 1, fp);
    map.map_read_cells(fp, 0);
    *(int *)((char *)this + (29628)) = 1;
    ((G9S5 *)((char *)this + (29656)))->f4f7120(fp, 1, 0);
    eng_free(fp);
    map.notify_loc(1);
    ((G9TmCall *)((char *)this + (31536)))->region_map_alloc(*(int *)((char *)this + (29812)), *(int *)((char *)this + (29816)));
    net_apply_cmd3_488610();
    return 1;
}
