#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
void __stdcall f46ba20() __asm__("__Z11pool_sub_10v");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
struct G11Rs {
    int f0, f4, n;
    int *tab;
    lom_iptr f10;
    int f14;
    lom_iptr f18, f1c, f20, f24;
    int f28, f2c, f30;
    lom_iptr f34, f38;
    int f3c;
    char q[0x154 - 0x40];
    int *arr;
    int f158;
    void tileset_free();
};
void G11Rs::tileset_free()
{
    if (tab != 0) {
        int i = 0;
        if (n > 0) {
            int off = 0;
            do {
                if (lom_cld(8, LOM_I2P(int *, ( ( lom_ix ( off ) - 0 ) / 44 * 48 + 0 ) + LOM_P2I(tab))) != 0)
                    eng_dbg_free((void *)lom_cld ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( off ) - 0 ) / 44 * 48 + 0 ) + LOM_P2I(tab) ) )), eng_dbg_file, 0x3f6, 0);
                i++;
                off += 0x2c;
            } while (i < n);
        }
        if (tab != 0)
            eng_dbg_free(tab, eng_dbg_file, 0x3f6, 0);
        tab = 0;
    }
    if (f18 != 0) {
        eng_dbg_free(LOM_I2P(void *, f18), eng_dbg_file, 0x3f6, 0);
        f18 = 0;
    }
    if (f24 != 0) {
        eng_dbg_free(LOM_I2P(void *, f24), eng_dbg_file, 0x3f6, 0);
        f24 = 0;
    }
    if (f34 != 0) {
        eng_dbg_free(LOM_I2P(void *, f34), eng_dbg_file, 0x3f6, 0);
        f34 = 0;
    }
    if (f38 != 0) {
        eng_dbg_free(LOM_I2P(void *, f38), eng_dbg_file, 0x3f6, 0);
        f38 = 0;
    }
    if (f1c != 0) {
        eng_dbg_free(LOM_I2P(void *, f1c), eng_dbg_file, 0x3f6, 0);
        f1c = 0;
    }
    if (f20 != 0) {
        eng_dbg_free(LOM_I2P(void *, f20), eng_dbg_file, 0x3f6, 0);
        f20 = 0;
    }
    if (f10 != 0) {
        eng_dbg_free(LOM_I2P(void *, f10), eng_dbg_file, 0x3f6, 0);
        f10 = 0;
    }
    int *a = arr;
    if (a != 0) {
        int *b = (int *)lom_vec_base(a);
        f539eb0(a, lom_vec_size(a), lom_vec_count(a), f46ba20);
        if (b != 0)
            eng_dbg_free(b, eng_dbg_file, 0x3f6, 0);
        arr = 0;
    }
    f2c = 0;
    f14 = 0;
    n = 0;
    f28 = 0;
    f4 = 0;
    f158 = 0;
    f0 = 0;
}
