#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char g_5a9e10[];
void G7Sx::f4b2df0()
{
    int tmp[4];
    ui_hotkeys_enabled = 1;
    w5e4 = 0;
    ((G7Sx1 *)s4c0)->surface_free();
    int *p = ((G7Sx2 *)s4e0)->widget_get_rect(tmp);
    ((G7Sc *)&g_5a9e10)->dirty_region_add_rect(*(G7Rect *)p);
}
