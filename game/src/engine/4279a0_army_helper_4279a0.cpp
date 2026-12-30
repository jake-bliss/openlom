#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct Buf {
    lom_iptr data;
    int size;
    void army_helper_4279a0(int idx);
    void a(int *) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
void Buf::army_helper_4279a0(int idx)
{
    int i = idx;
    char c = *LOM_I2P(char *, i + data);
    if (!(c & 8)) {
        c |= 8;
        i++;
        *LOM_I2P(char *, idx + data) = c;
        idx = i;
        a(&idx);
    }
}
