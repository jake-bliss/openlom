#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char g_5a9e10[];
void __fastcall g7_4b2820(char *p)
{
    int tmp[4];
    ((G7Sx1 *)(p + 8))->surface_free();
    ((G7Sx1 *)(p + (168)))->surface_free();
    *(int *)(p + 4) = 0;
    *(int *)p = 0;
    int *q = ((G7Sx2 *)(p + (72)))->widget_get_rect(tmp);
    ((G7Sc *)&g_5a9e10)->dirty_region_add_rect(*(G7Rect *)q);
    q = ((G7Sx2 *)(p + (232)))->widget_get_rect(tmp);
    ((G7Sc *)&g_5a9e10)->dirty_region_add_rect(*(G7Rect *)q);
}
