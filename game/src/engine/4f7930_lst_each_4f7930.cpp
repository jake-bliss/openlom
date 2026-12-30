#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10L5 : EntityTable {
    void lst_each_4f7930();
};
void G10L5::lst_each_4f7930()
{
    for (int i = first_dynamic; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0)
            e->vslot19();
    }
}
