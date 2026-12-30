#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::map_save_level(int x)
{
    char *nm = g_5cd358.f4b9570(0x44, x);
    void *fp = f539610(nm, str_mode_wb);
    if (fp == 0)
        return 0;
    ((G7Sub *)((char *)this + (40)))->f4f9c00(fp);
    eng_free(fp);
    g_5cd358.net_send_file_compressed(0x44, 0, x);
    return 1;
}
