#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
void __stdcall f50ce40() __asm__("__Z17tsprite_count_decv");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
struct T50d1a0 {
    char p[8];
    int *arr;
    void tsprite_type_table_free();
};
void T50d1a0::tsprite_type_table_free()
{
    if (arr != 0) {
        if (arr != 0) {
            int *b = (int *)lom_vec_base(arr);
            f539eb0(arr, lom_vec_size(arr), lom_vec_count(arr), f50ce40);
            if (b != 0)
                eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        }
        arr = 0;
    }
}
