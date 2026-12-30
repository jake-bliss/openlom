#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char map_entity_table[];
extern char message_format_buffer[];
int __cdecl f53a090(char *buf, const char *fmt, ...);
struct G5Ar1 { void f4225a0(void *b, int c) __asm__("__ZN2Ar15army_enter_siteEPS_i"); };
int __stdcall army_reenter_building(int *p)
{
    void *a = g_state.find(*p, 0);
    void *b = ((EntityTable *)&map_entity_table)->get((LOM_UNSHIFTED("src/eng/487d50_army_reenter_building.cpp:11: []: object of unknown layout"), p[1]));
    if (a != 0 && b != 0) {
        ((G5Ar1 *)a)->f4225a0(b, 1);
        return 1;
    }
    f53a090(message_format_buffer, "Error: Army #%d failed to re-enter building #%d", *p, (LOM_UNSHIFTED("src/eng/487d50_army_reenter_building.cpp:16: []: object of unknown layout"), p[1]));
    return 0;
}
