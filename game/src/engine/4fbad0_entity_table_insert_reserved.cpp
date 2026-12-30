#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T4fbad0 : EntityTable {
    int entity_table_insert_reserved();
};
int T4fbad0::entity_table_insert_reserved()
{
    if (aux == 0)
        return 0;
    for (int i = 0; i < first_dynamic; i++)
        insert((Entity *)lom_vec_at(aux, i));
    return 1;
}
