#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char g_448550[] __asm__("__Z15bldg_sub_579084v");
void __stdcall vec_dtor(void *p, int size, int count, void *d);
void __stdcall dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
extern char eng_dbg_file[];
struct Self {
    void building_requirements_clear();
};
void Self::building_requirements_clear()
{
    void *p = PF(this, void *, 8);
    if (p) {
        if (p) {
#ifdef __LP64__
            dbg_free(lom_vec_destroy(p, (void (*)(void *))&g_448550), eng_dbg_file, 0x3f6, 0);
#else
            int *base = (int *)lom_vec_base(p);
            vec_dtor(p, lom_vec_size(p), lom_vec_count(p), (void *)&g_448550);
            if (base)
                dbg_free(base, eng_dbg_file, 0x3f6, 0);
#endif
        }
        PF(this, void *, 8) = 0;
    }
}
