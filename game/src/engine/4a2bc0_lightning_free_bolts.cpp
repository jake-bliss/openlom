#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __stdcall f51bc30() __asm__("__Z7op_noopP10GameScript");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void G7Sl::lightning_free_bolts()
{
    int *a = LOM_I2P(int *, p18);
    if (a != 0) {
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f51bc30);
            if (b != 0)
                eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        }
        p18 = 0;
    }
}
