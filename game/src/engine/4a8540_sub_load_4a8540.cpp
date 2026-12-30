#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Map::f4a8540()
{
    void *fp = f539610(g7_4a4810(), str_mode_wb);
    if (fp == 0)
        return 0;
    ((G7Sub *)((char *)this + (40)))->f4f6c60(fp);
    eng_free(fp);
    return 1;
}
