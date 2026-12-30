#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
G1DNode *G1DTab::world_find_artifact_in_entities(int key, int *out, int *aux)
{
    if (slots == 0)
        return 0;
    int i = first;
    if (i > top)
        return 0;
    do {
        char *e = (char *)slots[i];
        if (e != 0) {
            switch (PF(e, int, 8)) {
            case 0:
                break;
            case 2:
                e = (*(char * *)((char *)(lom_kind(e, "building")) + (144)));
                break;
            case 3:
                e = (*(char * *)((char *)(lom_kind(e, "city")) + (136)));
                break;
            case 1:
                e = (*(char * *)((char *)(lom_kind(e, "tsprite")) + (176)));
                break;
            default:
                e = 0;
            }
            if (e != 0) {
                G1DNode *r = ((G1DFA *)e)->army_find_artifact_in_units(key, aux);
                if (r != 0) {
                    *out = i;
                    return r;
                }
            }
        }
        i++;
    } while (i <= top);
    return 0;
}
