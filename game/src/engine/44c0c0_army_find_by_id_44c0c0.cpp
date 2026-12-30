#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/army_item.h"
char *__stdcall army_find_by_id_44c0c0(int id, int *out)
{
    char *a = map_entity_table.f4fbed0(0);
    while (a) {
        int n = *(int *)(a + (152));
        for (int i = 0; i < n; i++) {
            if (*(int *)(a + (440) + ((lom_ix(i * 0x4c) - 0) / 76 * 120 + 0)) == id) {
                *out = i;
                return a;
            }
        }
        a = map_entity_table.f4fbed0(a);
    }
    return 0;
}
