#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T47e990 {
    void dt() __asm__("__ZN4Cls7D1Ev");
    T47e990 *follower_scalar_dtor(unsigned fl);
};
T47e990 *T47e990::follower_scalar_dtor(unsigned fl)
{
    dt();
    if ((fl & 1) && this != 0)
        eng_dbg_free(this, eng_dbg_file, 0x3eb, 0);
    return this;
}
