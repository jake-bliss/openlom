#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T4f5d20 : EntityTable {
    void entity_table_reset();
};
void T4f5d20::entity_table_reset()
{
    int i;
    for (i = 0; i < cap; i++) {
        Entity *e = slots[i];
        if (e != 0 && e->class_id != 8 && e != 0)
            lom_delete(e);
        slots[i] = 0;
        sorted[i] = 0;
    }
    lom_cst(8, &(sorted_count),  (0));
    lom_cst(8, &(max_used),  (0));
    entity_table_insert_reserved();
    next_artifact_id = 0;
    if (g_rec_5a8078[local_player_record_index].state != 3 && next_object_uid != 0)
        g_5d3344 = next_object_uid;
    next_object_uid = 0;
}
