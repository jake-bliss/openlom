#include "../../include/lom/unit.h"
#ifdef __LP64__
extern char eng_dbg_file[];
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G6ImpArr.h"
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct __attribute__((aligned(8))) G6Pl5 : G6PlB {
    char b[LOM_FONTSZ];
#ifdef __LP64__
    G6Pl5(lom_iptr a, int b, int c, int d) __asm__("__lom_thisret___ZN4G4CT7f47eb20Eliii");
#else
    G6Pl5(int a, int b, int c, int d);
#endif
};
struct G6ImpArr : G6ImpArr_c {
    lom_iptr graphic_get_page(int i);
    int graphic_new_font_from_page(int a, int b, int c, int d);
};
int G6ImpArr::graphic_new_font_from_page(int a, int b, int c, int d)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    lom_iptr k = graphic_get_page(a);
    if (k == 0)
        return -1;
    G6Pl5 *q = new G6Pl5(k, b, c, d);
    s->p = q;
    if (q == 0)
        return -1;
    lom_cst(8, &(s->kind),  (5));
    return i;
}
#else
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z);
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
struct G6PlB {
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G6Pl5 : G6PlB {
    char b[0x1c14];
    G6Pl5(int a, int b, int c, int d);
};
struct G6ImpArr : G6ImpArr_c {
    int graphic_get_page(int i);
    int graphic_new_font_from_page(int a, int b, int c, int d);
};
int G6ImpArr::graphic_new_font_from_page(int a, int b, int c, int d)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    int k = graphic_get_page(a);
    if (k == 0)
        return -1;
    G6Pl5 *q = new G6Pl5(k, b, c, d);
    s->p = q;
    if (q == 0)
        return -1;
    s->kind = 5;
    return i;
}
#endif
