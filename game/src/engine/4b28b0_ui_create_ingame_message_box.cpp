#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char g_55ce58[];
void G7Sx::ui_create_ingame_message_box(int p)
{
    G7Rc r;
    char *buf = (char *)this + (536);
    ui_hotkeys_enabled = 0;
    w5e4 = 1;
    memset(buf, 0, 0x64);
    f53a090(buf, (char *)&g_55ce58);
    int pl = local_player_record_index;
    G7Cv *cv = (G7Cv *)s4c0;
    *(int *)((char *)this + (532)) = p;
    *(int *)((char *)this + (528)) = pl;
    *(int *)((char *)this + (636)) = 3;
    cv->surface_allocate(0x280, 0xe, 1);
    cv->f497270(0, 0, cv->w4, cv->w8, 0);
    cv->f497270(0, 0, cv->w4, cv->w8, 1);
    r.a = 0;
    r.b = 0;
    r.c = 0x27f;
    r.d = 0xe;
    (*(G7Dst **)((char *)this + (2104)))->f47f230(cv, buf, &r, 2, -1, 0);
}
