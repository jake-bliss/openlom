#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
extern char g_55cc18[];
struct Item4af2c0 {
    void f49ab90(int) __asm__("__ZN4G6Sn7f49ab90Ei");
    int f49b450(void *, int) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct __attribute__((aligned(8))) Loc4af2c0 {
    char b[12];
    Loc4af2c0(const char *s) __asm__("__ZN4G6LsC1EPPc");
};
struct Pool4af2c0 {
    int graphic_new_imp(void *, Loc4af2c0 *) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
    Item4af2c0 *graphic_get_imp(int) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
extern Pool4af2c0 imp_table;
extern int sprite_zoom_mode;
extern int g_5aa780b;
void *__stdcall f4b0b80(int, lom_iptr, int) __asm__("__Z9g7_4b0b80jPii");
int __stdcall cls9_tu_4af2c0(int *pidx, int *pstamp, int a, lom_iptr b, int c)
{
    if (*pidx < 0) {
        void *r = f4b0b80(a, b, c);
        if (!r)
            return -1;
        Loc4af2c0 loc((const char *)&g_55cc18);
        *pidx = imp_table.graphic_new_imp(r, &loc);
        *pstamp = sprite_zoom_mode;
        Item4af2c0 *x = imp_table.graphic_get_imp(*pidx);
        if (x)
            x->f49ab90(1);
        return *pidx;
    }
    int cur = g_5aa780b;
    int st = *pstamp;
    if (st != cur) {
        void *bb = f4b0b80(a, b, c);
        if (!bb)
            return -1;
        Item4af2c0 *y = imp_table.graphic_get_imp(*pidx);
        if (!y)
            return -1;
        if (!y->f49b450(bb, 0))
            return -1;
        *pstamp = g_5aa780b;
        g_res.state_reset_4f6670(y);
    }
    return *pidx;
}
