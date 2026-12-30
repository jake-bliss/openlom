#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct G8Pe {
#ifdef __LP64__
    char *a;
#else
    int a;
#endif
    G8Pe() __asm__("__lom_thisret___ZN4G12L7f52b240Ev");
    ~G8Pe() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G8Px {
    int cap;
    char lom_gap_0[4]; int cnt;
    G8Pe *data;
    void ptr_array_free() __asm__("__ZN4G8Pa14ptr_array_freeEv");
    int pa_alloc_4c3a30(int n);
};
int G8Px::pa_alloc_4c3a30(int n)
{
    if (n < 1)
        return 0;
    ptr_array_free();
    data = new G8Pe[n];
    if (data == 0)
        return 0;
    lom_cst(8, &(cap),  (n));
    lom_cst(8, &(cnt),  (0));
    return 1;
}
