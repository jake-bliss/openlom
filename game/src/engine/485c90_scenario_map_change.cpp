#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5ResV { void *f4fe6e0(char *name) __asm__("__ZN5G10Op21file_open_local_or_cdEPc"); };
struct G5GsAD : GameState { int scenario_map_change(char *name); };
int G5GsAD::scenario_map_change(char *name)
{LOM_UNSHIFTED("src/eng/485c90_scenario_map_change.cpp: view unknown step: A:__ZN6G5GsAD19scenario_map_changeEPc:t + 0x0 as A:__ZN3Map10tile_flagsEi:t"); LOM_UNSHIFTED("src/eng/485c90_scenario_map_change.cpp: view unknown step: A:__ZN6G5GsAD19scenario_map_changeEPc:t + 0x0 as T:EntityTable#5d90d49d"); LOM_UNSHIFTED("src/eng/485c90_scenario_map_change.cpp: view unknown step: A:__ZN6G5GsAD19scenario_map_changeEPc:t + 0x0 as T:G10Lc@src/eng/4fd670_entity_table_remove_non_armies.cpp"); LOM_UNSHIFTED("src/eng/485c90_scenario_map_change.cpp: view unknown step: A:__ZN6G5GsAD19scenario_map_changeEPc:t + 0x0 as T:G9Tm#8a4100c0"); LOM_UNSHIFTED("src/eng/485c90_scenario_map_change.cpp: view unknown step: A:__ZN6G5GsAD19scenario_map_changeEPc:t + 0x0 as T:T4b1410@src/eng/4b1410_map_path_alloc.cpp");
    void *fp = ((G5ResV *)&g_res)->f4fe6e0(name);
    if (fp == 0)
        return 0;
    map.table.f4fd670();
    eng_fread(this, 4, 1, fp);
    map.map_read_cells(fp, 0);
    map.f08 = 0;
    map.table.f4f7120(fp, 1, 0);
    eng_free(fp);
    map.notify_loc(1);
    map.tm_sub.region_map_alloc(map.lw, map.lh);
    return 1;
}
