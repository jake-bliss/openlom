#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T511390 {
    void d() __asm__("__ZN5Cls50D1Ev");
    T511390 *tsprite_scalar_deleting_dtor(unsigned fl);
};
T511390 *T511390::tsprite_scalar_deleting_dtor(unsigned fl)
{
    d();
    if ((fl & 1) && this != 0)
        eng_dbg_free(this, eng_dbg_file, 0x3eb, 0);
    return this;
}
