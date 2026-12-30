#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G6ImpArr.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct __attribute__((aligned(8))) G6Pl7 : G6PlB {
    char b[0x38];
    G6Pl7(int a, int b, lom_iptr c, int d, lom_iptr e, int f, int g) __asm__("__ZN4G6TxC1EiiPciP6G6Fontii");
char lom_gap_0[8]; };
struct G6ImpArr : G6ImpArr_c {
    void *f492de0(int i);
    int graphic_new_edit_box(int a, int b, lom_iptr c, int d, int e, int f, int g);
};
int G6ImpArr::graphic_new_edit_box(int a, int b, lom_iptr c, int d, int e, int f, int g)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    void *k = f492de0(e);
    if (k == 0)
        return -1;
    G6Pl7 *q = new G6Pl7(a, b, c, d, LOM_P2I(k), f, g);
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (7));
    return i;
}
