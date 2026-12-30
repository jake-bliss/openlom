#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Bits {
    unsigned char *p;
    int path_pool_get_step(int i);
};
int Bits::path_pool_get_step(int i)
{
    if (i < 0)
        return 8;
    return p[i] & 7;
}
