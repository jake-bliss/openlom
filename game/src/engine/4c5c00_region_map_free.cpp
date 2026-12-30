#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void __stdcall map_region_dtor_thunk() __asm__("__ZN4G9Ob21map_region_dtor_thunkEv");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void G9Tm::region_map_free()
{
    EnterCriticalSection(cs);
    if (a0 != 0) {
        eng_dbg_free(a0, eng_dbg_file, 0x3f6, 0);
        a0 = 0;
    }
    G9Sc *a = arr;
    if (a != 0) {
        int *b = (int *)lom_vec_base(a);
        f539eb0(a, lom_vec_size(a), lom_vec_count(a), map_region_dtor_thunk);
        if (b != 0)
            eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        arr = 0;
    }
    dflt.map_region_free();
    region_map_free_work_queue();
    region_map_reset();
    LeaveCriticalSection(cs);
}
