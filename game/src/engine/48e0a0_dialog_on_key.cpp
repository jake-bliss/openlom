#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "lom_enhanced.h"
#endif
int G5Win2::dialog_on_key(int a, int b)
{
    G5Win2 *t = this;
    for (;;) {
        if (a == 0x1b && b != 0 && g5_unit != 0) {
            unsigned f = (((lom_win *)(t))->f0c[2].f0);
            int *q = (int *)(((lom_win *)(t))->f0c[2].f4);
#ifdef __LP64__
            if ((char)f == 6 && (f & 0x100) == 0 && 0 < ((ScriptProc *)q)->count) {
#else
            if ((char)f == 6 && (f & 0x100) == 0 && 0 < q[1]) {
#endif
                g5_unit->f4d09a0((((lom_win *)(t))->f0c[2].f0), (int *)(((lom_win *)(t))->f0c[2].f4), 0);
                return 1;
            }
        }
        if (a == 0xd && b != 0 && g5_unit != 0) {
            unsigned f = (((lom_win *)(t))->f0c[3].f0);
            int *q = (int *)(((lom_win *)(t))->f0c[3].f4);
#ifdef __LP64__
            if ((char)f == 6 && (f & 0x100) == 0 && 0 < ((ScriptProc *)q)->count) {
#else
            if ((char)f == 6 && (f & 0x100) == 0 && 0 < q[1]) {
#endif
                g5_unit->f4d09a0((((lom_win *)(t))->f0c[3].f0), (int *)(((lom_win *)(t))->f0c[3].f4), 0);
                return 1;
            }
        }
#ifdef __LP64__
        if (g_583610w != 0) {
            int used = ((G5Win2 *)g_583610w)->dialog_item_on_key(a, b);
            if (used || !lom_fix(FIX_KEY_GUARD))
                return used;
        }
#else
        if (g_583610w != 0)
            return ((G5Win2 *)g_583610w)->dialog_item_on_key(a, b);
#endif
        if ((*(unsigned char *)((char *)t + (8)) & 4) != 0) {
            t = *(G5Win2 **)t;
            if (t == 0)
                return 0;
            continue;
        }
        return 1;
    }
}
