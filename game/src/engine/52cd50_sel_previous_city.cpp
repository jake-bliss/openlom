#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Z7::sel_previous_city()
{
    int id = ((G12Tab *)&map_entity_table)->f4518d0(f00, sel_get_current_city_id());
    lom_uptr a = ((G12Cb *)&g_5aa12c)->f482ac0(id, 3);
    if (a != 0) {
        ((G12Bt *)this)->sel_select_city(id);
        if (f2e8 != 6)
            ((G12Un48 *)a)->f41fda0();
    }
    ((G12Cm *)&g12_5ae958)->f47af50();
}
