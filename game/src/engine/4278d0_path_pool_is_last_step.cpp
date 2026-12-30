#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Bits {
    unsigned char *p;
    int path_pool_is_last_step(int i);
};
int Bits::path_pool_is_last_step(int i)
{
    if (i < 0)
        return 1;
    return (p[i] >> 3) & 1;
}
