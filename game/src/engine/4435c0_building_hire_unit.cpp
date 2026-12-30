#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameState g_5aa12c;
struct Self : Entity {
    int building_hire_unit(int a, int b, int c);
};
int Self::building_hire_unit(int a, int b, int c)
{
    int buf[5];
    if (!building_check_hire_cost(a, b, buf, 1))
        return 0;
    g_5aa12c.net_send_hire_unit(id, a, b, c);
    return 1;
}
