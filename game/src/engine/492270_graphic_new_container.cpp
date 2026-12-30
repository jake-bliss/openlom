#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G6ImpArr.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct __attribute__((aligned(8))) G6Pl11 : G6PlB {
    char b[0x54];
    G6Pl11(lom_iptr x) __asm__("__lom_thisret___ZN6G3MObj16copy_ctor_46b8b0EPi");
char lom_gap_0[36]; };
struct G6ImpArr : G6ImpArr_c {
    int graphic_new_container(lom_iptr a);
};
int G6ImpArr::graphic_new_container(lom_iptr a)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    G6Pl11 *q = new G6Pl11(a);
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (11));
    return i;
}
