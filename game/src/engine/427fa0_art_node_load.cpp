#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" int f5397f0(void *, int, int, void *);
extern int next_artifact_id;
struct ArmyH : ArmyA {
    int art_node_load(void *fp);
};
int ArmyH::art_node_load(void *fp)
{
    if (f5397f0(this, 4, 1, fp) != 1)
        return 0;
    if (f5397f0((char *)this + 4, 4, 1, fp) != 1)
        return 0;
    int *p = (int *)((char *)this + 0xc);
    if (f5397f0(p, 4, 1, fp) != 1)
        return 0;
    if ((*(int *)&g_state) >= 0x4b) {
        if (f5397f0((char *)this + 8, 4, 1, fp) != 1)
            return 0;
    } else {
        *(int *)((char *)this + 8) = 0;
    }
    if ((*(int *)&g_state) >= 0x58) {
        if (f5397f0((char *)this + 0x10, 4, 1, fp) != 1)
            return 0;
    } else {
        *(int *)((char *)this + 0x10) = 0;
    }
    int x = *p;
    if (x + 1 >= next_artifact_id)
        next_artifact_id = x + 1;
    return 1;
}
