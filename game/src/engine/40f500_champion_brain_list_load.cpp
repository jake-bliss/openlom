#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CListC::champion_brain_list_load(int *fp)
{
    champion_brain_list_clear();
    G1CNodeC node;
    int count;
    if (eng_fread(&count, 4, 1, fp) != 1)
        return 0;
    for (; count != 0; count--) {
        if (node.champion_brain_read(fp) == 0)
            return 0;
        if (champion_brain_list_set(&node) < 0)
            return 0;
    }
    return 1;
}
