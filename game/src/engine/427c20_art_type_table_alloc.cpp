#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CArtTab::art_type_table_alloc(int n)
{
    ((G1CVmLink *)art_type_field_table)->f4d61b0(g_5788d0);
    ((G1CVmLink *)art_node_field_table)->f4d61b0(g_578980);
    if (n < 1)
        return 0;
    art_type_table_free();
    arr = new G1CRec80[n];
    if (arr == 0)
        return 0;
    cap = n;
    cnt = 0;
    return 1;
}
