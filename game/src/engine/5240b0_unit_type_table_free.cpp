#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void __stdcall f529820() __asm__("__Z18static_dtor_529820v");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void G12Pool::unit_type_table_free()
{
    if (arr != 0) {
        int *a = (int *)arr;
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f529820);
            if (b != 0)
                eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        }
        arr = 0;
    }
}
