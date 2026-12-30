#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::f4a85f0()
{
    char *nm = g_5cd358.f4b9570(0x53, -1);
    void *fp = f539610(nm, str_mode_wb);
    if (fp == 0)
        return 0;
    ((G7Sub *)((char *)this + (40)))->f4f7c50(fp);
    eng_free(fp);
    return 1;
}
