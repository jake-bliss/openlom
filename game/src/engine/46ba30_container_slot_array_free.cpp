#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
void __stdcall f46ba20() __asm__("__Z11pool_sub_10v");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
struct G3EPool {
    char p[4];
    int *arr;
    int pad;
    int fc;
    void container_slot_array_free();
};
void G3EPool::container_slot_array_free()
{
    int *a = arr;
    if (a != 0) {
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f46ba20);
            if (b != 0)
                eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        }
        arr = 0;
    }
    fc = 0;
}
