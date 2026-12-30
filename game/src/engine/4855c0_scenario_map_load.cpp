#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g9tmcall.h"
#include "../../include/lom/types/c_tableb9call.h"
#include "../../include/lom/types/g9_records.h"
struct G5GsAC : GameState { int scenario_map_load(char *name); };
int G5GsAC::scenario_map_load(char *name)
{
    void *fp = g_res.file_open_local_or_cd(name);
    if (fp == 0)
        return 0;
    eng_fread(this, 4, 1, fp);
    map.map_read_cells(fp, 1);
    *(int *)((char *)this + (29628)) = 0;
    ((TableB9Call *)((char *)this + (29656)))->f4f7120(fp, 0, 0);
    if (*(int *)this >= 100)
        ((G9Fl *)((char *)this + (30760)))->scenario_flags_read(fp);
    else
        ((G9Fl *)((char *)this + (30760)))->scenario_flags_reset();
    eng_free(fp);
    map.notify_loc(1);
    ((G9TmCall *)((char *)this + (31536)))->region_map_alloc(*(int *)((char *)this + (29812)), *(int *)((char *)this + (29816)));
    return 1;
}
