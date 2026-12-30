#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::f52b110()
{
    G12UD *r = f521e00();
    if (r != 0) {
        switch (r->f1c) {
        case 0:
            if (unit_get_special_effect(0) != 0)
                return 1;
            break;
        case 1:
            if (unit_get_special_effect(1) != 0)
                return 1;
            break;
        case 2:
            if (unit_get_special_effect(2) != 0)
                return 1;
            break;
        case 3:
            if (unit_get_special_effect(3) != 0)
                return 1;
            break;
        case 4:
            if (unit_get_special_effect(4) != 0)
                return 1;
            break;
        case 5:
            if (unit_get_special_effect(5) != 0)
                return 1;
            break;
        }
    }
    return 0;
}
