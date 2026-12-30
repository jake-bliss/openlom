#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DSpTab {
    int cap, cnt;
    G1DSp *arr;
};
void __fastcall aura_type_table_free_images(G1DSpTab *p)
{
    for (int i = 0; i < p->cnt; i++)
        p->arr[i].aura_type_free_images();
}
