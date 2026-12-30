#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G6ImpArr.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
extern int surface_memory_bytes;
struct G6Pl {
    lom_iptr a0;
    int w; char lom_gap_0[4]; int  h; char lom_gap_1[4]; int  pitch; char lom_gap_2[4]; int  x10; char lom_gap_3[4]; int  flags;
    void *z18;
    char *z1c;
    void surface_clear_fields();
    int surface_allocate(int a, int b, int c);
    void surface_free();
    G6Pl() { surface_memory_bytes += 0x20; surface_clear_fields(); }
    ~G6Pl() { surface_memory_bytes -= 0x20; surface_free(); }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G6ImpArr : G6ImpArr_c {
    int graphic_new_page(int a, int b, int c);
};
int G6ImpArr::graphic_new_page(int a, int b, int c)
{
    int i = graphic_find_free_slot();
    G6Imp *s = graphic_slot_at(i);
    if (s == 0)
        return -1;
    G6Pl *q = new G6Pl;
    s->p = q;
    if (q == 0)
        return -1;
    if (q->surface_allocate(a, b, c) == 0) {
        lom_delete((G6Pl *)s->p);
        s->p = 0;
        return -1;
    }
    lom_cst(8, &(s->kind),  (1));
    return i;
}
