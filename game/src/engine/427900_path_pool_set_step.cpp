#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Bits {
    unsigned char *p;
    void path_pool_set_step(int i, unsigned char v);
};
void Bits::path_pool_set_step(int i, unsigned char v)
{
    if (p[i] & 8) {
        p[i] = v;
        p[i] |= 8;
    } else {
        p[i] = v;
    }
}
