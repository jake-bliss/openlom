#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/army_unit.h"
extern char message_format_buffer[];
int __cdecl f53a090(char *buf, const char *fmt, ...);
int __stdcall army_merge_by_ids(int *p)
{
    ArmyUnit *a = g_state.find_unit(*p, 0);
    ArmyUnit *b = g_state.lookup_unit((LOM_UNSHIFTED("src/eng/487e10_army_merge_by_ids.cpp:9: []: object of unknown layout"), p[1]), 0x2f);
    if (a != 0 && b != 0) {
        a->f415fd0(b);
        return 1;
    }
    f53a090(message_format_buffer, "Error: Army #%d failed to merge with army #%d", *p, (LOM_UNSHIFTED("src/eng/487e10_army_merge_by_ids.cpp:14: []: object of unknown layout"), p[1]));
    return 0;
}
