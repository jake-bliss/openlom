#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
int E4Vw::f5192d0(char k)
{
    int *p = (int *)this;
    int dx, dy;
    int y = p[(110)];
    int x = p[(109)];
    E4Rc r = {x, y, x + 0x280, y + 0x180};
    f5192b0(r);
    p[(132)]++;
    if (p[(132)] >= p[(124)] / p[(120)])
        p[(134)] = 0;
    f518c50(*(E4Rc *)&p[(111)], *(E4Rc *)&p[(115)], 1);
    dx = 0;
    dy = 0;
    switch (k) {
    case 7:
        dx = -p[(120)];
        dy = -p[(121)];
        break;
    case 1:
        dx = p[(120)];
    case 0:
        dy = -p[(121)];
        break;
    case 2:
        dx = p[(120)];
        break;
    case 3:
        dx = p[(120)];
        dy = p[(121)];
        break;
    case 5:
        dx = -p[(120)];
    case 4:
        dy = p[(121)];
        break;
    case 6:
        dx = -p[(120)];
        break;
    case -1:
        break;
    }
    if (p[(134)] != 0) {
        p[(109)] += dx;
        p[(110)] += dy;
    }
    p[(106)] -= dx;
    p[(107)] -= dy;
    map_entity_table.f4f6540(-dx, -dy);
    g_5a9e04.f472b80(-dx, -dy);
    return 1;
}
