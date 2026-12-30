#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DTab2 {
    char p[0x4848];
    char lom_gap_0[11152]; G1DTab t;
#ifdef __LP64__
    G1DNode *world_find_artifact(int key, int *out, int *aux);
#else
    void world_find_artifact(int key, int *out, int *aux);
#endif
};
#ifdef __LP64__
G1DNode *G1DTab2::world_find_artifact(int key, int *out, int *aux)
{
    return t.world_find_artifact_in_entities(key, out, aux);
}
#else
void G1DTab2::world_find_artifact(int key, int *out, int *aux)
{
    t.world_find_artifact_in_entities(key, out, aux);
}
#endif
