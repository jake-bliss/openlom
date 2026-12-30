#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern Map g_5ae958;
extern char g_5ae935;
struct Self : ArmyUnit {
    int army_can_step_dir(int a, int b);
};
int Self::army_can_step_dir(int a, int b)
{
    unsigned fl;
    int r = army_tu_4208d0(a, b);
    if (r == a)
        return 0;
    if (g_sort_mode == 2 && (g_5ae935 == 8 || g_5ae935 == 6)) {
        g_5ae958.get_flagword(&fl, r);
        if (fl & 0x400000)
            return 0;
    }
    return 1;
}
