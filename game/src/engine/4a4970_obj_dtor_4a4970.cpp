#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void __stdcall f46ba20() __asm__("__Z11pool_sub_10v");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
G7Mp::~G7Mp()
{
    g_5838a4 -= 0x308;
    f4a4b00(1);
    map_path_free();
    if (lom_cld(8, &(fa8)) != 0) {
        g_5838a4 -= fb8 * fbc * 8;
        if (lom_cld(8, &(fa8)) != 0)
            eng_dbg_free((void *)lom_cld(8, &(fa8)), eng_dbg_file, 0x3f6, 0);
        lom_cst(8, &(fa8),  (0L));
    }
    if (lom_cld(8, &(fac)) != 0) {
        g_5838a4 -= fb8 * fbc * 0x10;
        int *a = (int *)lom_cld(8, &(fac));
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f46ba20);
            if (b != 0)
                eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        }
        lom_cst(8, &(fac),  (0L));
    }
}
