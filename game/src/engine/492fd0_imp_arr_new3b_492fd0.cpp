#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G6ImpArr.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
extern int g_583654;
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G6Pl3 : G6PlB {
#ifdef __LP64__
    lom_iptr a, b, c;
    int d;
    lom_iptr e;
#else
    int a, b;
    int c;
    int d, e;
#endif
    int f;
    void f4958e0();
#ifdef __LP64__
    G6Pl3(lom_iptr a_, lom_iptr b_, lom_iptr c_, lom_iptr e_) { g_583654 += 0x18; a = a_; b = b_; c = c_; e = e_; d = 0; f4958e0(); }
#else
    G6Pl3(int a_, int b_, lom_iptr c_, int e_) { g_583654 += 0x18; a = a_; b = b_; c = c_; e = e_; d = 0; f4958e0(); }
#endif
};
struct G6ImpArr : G6ImpArr_c {
    void *graphic_get_button_frame(int i);
    void *f492de0(int i);
    int f492fd0(int a, lom_iptr b, int c);
};
int G6ImpArr::f492fd0(int a, lom_iptr b, int c)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    void *k = graphic_get_button_frame(a);
    if (k == 0)
        return -1;
    void *k2 = f492de0(c);
    if (k2 == 0)
        return -1;
    G6Pl3 *q = new G6Pl3(LOM_P2I(k), 0, b, LOM_P2I(k2));
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (3));
    return i;
}
