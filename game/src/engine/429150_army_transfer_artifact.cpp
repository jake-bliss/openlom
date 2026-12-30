#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DGs : GameState {
    int army_transfer_artifact(int a, int ai, int b, int bi, int key);
};
int G1DGs::army_transfer_artifact(int a, int ai, int b, int bi, int key)
{
    Entity *x = lookup_army(a, 0x2f);
    if (x == 0)
        return 0;
    Entity *y = lookup_army(b, 0x2f);
    if (y == 0)
        return 0;
    return this->army_transfer_artifact_between_units(x, ai, y, bi, key);
}
