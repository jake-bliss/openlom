#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/g9_records.h"
#include "../../include/lom/types/c_g7mapcall.h"
#include "../../include/lom/types/g9_records.h"
extern char str_mode_wb[];
extern int save_version;
void *__cdecl f539610(char *name, char *mode);
struct G5GsAB : GameState { int scenario_map_save(char *name); };
int G5GsAB::scenario_map_save(char *name)
{
    void *fp = f539610(name, str_mode_wb);
    if (fp == 0)
        return 0;
    (LOM_UNSHIFTED("src/eng/485550_scenario_map_save.cpp:14: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&save_version, 4, 1, fp));
    ((G7MapCall *)((char *)this + (29616)))->map_write_cells(fp);
    ((G9Lq *)((char *)this + (29656)))->map_write_scenario_sprites(fp);
    ((G9Fl *)((char *)this + (30760)))->scenario_flags_write(fp);
    eng_free(fp);
    return 1;
}
