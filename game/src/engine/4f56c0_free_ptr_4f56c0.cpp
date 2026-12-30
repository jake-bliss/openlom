#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
struct G10Fp {
    void *p;
    void free_ptr_4f56c0();
};
void G10Fp::free_ptr_4f56c0()
{
    if (p != 0)
        eng_dbg_free(p, str_storm_h_path_newerstorm, 0x3f6, 0);
}
