#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Self {
    Self *building_scalar_dtor(unsigned flags);
    void a() __asm__("__ZN5BldgCD1Ev");
};
Self *Self::building_scalar_dtor(unsigned flags)
{
    a();
    if ((flags & 1) && this)
        eng_dbg_free(this, eng_dbg_file, 0x3eb, 0);
    return this;
}
