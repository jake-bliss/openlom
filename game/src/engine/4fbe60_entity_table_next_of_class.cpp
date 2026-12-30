#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Fe : Entity {};
struct G10Fl : EntityTable {
    G10Fe *entity_table_next_of_class(G10Fe *after, int key);
};
G10Fe *G10Fl::entity_table_next_of_class(G10Fe *after, int key)
{
    Entity **a = slots;
    Entity *e = after;
    if (a != 0) {
        int i = e == 0 ? first_dynamic : e->id + 1;
        int h = max_used;
        while (i <= h) {
            e = a[i];
            if (e != 0 && e->class_id == key) {
                int off = i * 4;
                lom_cst(8, &((*(int *)((char *)a[i] + (80)))),  (i));
                return static_cast<G10Fe *>(slots[i]);
            }
            i++;
        }
    }
    return 0;
}
