#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
int *__cdecl f427b80(int) __asm__("__Z12art_type_defi");
struct G1CPoolT { G1DNode *f42d440() __asm__("__ZN7G1DPool19art_pool_alloc_nodeEv"); };
G1DNode *G1DSelf::art_list_create_artifact(int type)
{
    f48 = -1;
    f24 |= 8;
    int *d = f427b80(type);
    if (d == 0)
        return 0;
    G1DNode *n = ((G1CPoolT *)&g_578818)->f42d440();
    if (n == 0)
        return 0;
    n->id = type;
    n->f4 = d[(5)];
    n->f8 = d[(6)];
    n->f10 = 0;
    n->fc = next_artifact_id;
    next_artifact_id++;
    art_list_push_node(n);
    return n;
}
