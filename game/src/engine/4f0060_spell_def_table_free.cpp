#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char g_4efd60[] __asm__("__Z14cls4_count_decv");
void __stdcall vec_dtor(void *p, int size, int count, void *d);
void __stdcall dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
extern char eng_dbg_file[];
struct Self {
    void spell_def_table_free();
};
void Self::spell_def_table_free()
{
    void *p = PF(this, void *, 16);
    if (p) {
        if (p) {
#ifdef __LP64__
            dbg_free(lom_vec_destroy(p, (void (*)(void *))&g_4efd60), eng_dbg_file, 0x3f6, 0);
#else
            int *base = (int *)lom_vec_base(p);
            vec_dtor(p, lom_vec_size(p), lom_vec_count(p), (void *)&g_4efd60);
            if (base)
                dbg_free(base, eng_dbg_file, 0x3f6, 0);
#endif
        }
        PF(this, void *, 16) = 0;
    }
}
