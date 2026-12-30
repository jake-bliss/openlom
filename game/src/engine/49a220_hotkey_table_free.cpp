#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
extern char g_51bc30[] __asm__("__Z7op_noopP10GameScript");
void __stdcall vec_dtor(void *p, int size, int count, void *d);
void G6Tab::hotkey_table_free()
{
    void *p = v;
    if (p) {
        if (p) {
#ifdef __LP64__
            eng_dbg_free(lom_vec_destroy(p, (void (*)(void *))&g_51bc30), eng_dbg_file, 0x3f6, 0);
#else
            int *base = (int *)lom_vec_base(p);
            vec_dtor(p, lom_vec_size(p), lom_vec_count(p), (void *)&g_51bc30);
            if (base)
                eng_dbg_free(base, eng_dbg_file, 0x3f6, 0);
#endif
        }
        v = 0;
    }
}
