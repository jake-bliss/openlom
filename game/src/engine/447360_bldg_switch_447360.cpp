#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/bldg_unit.h"
struct Self : BldgUnit {
    void bldg_switch_447360(int a);
};
void Self::bldg_switch_447360(int a)
{
    switch (f56) {
    case 0:
        f4473e0();
        break;
    case 1:
        f4476c0();
        break;
    case 2:
        bldg_tu_447b00();
        break;
    case 3:
        f4485c0();
        break;
    case 4:
        bldg_helper_448870();
        break;
    case 5:
        bldg_helper_448a60();
        break;
    case 6:
        building_holy_gateway_effect(a);
        break;
    case 7:
        bldg_helper_448e40(a);
        break;
    }
}
