#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_51bc30[] __asm__("__Z7op_noopP10GameScript");
void __stdcall vec_dtor(void *p, int size, int count, void *d);
void G8Ar::quest_list_free()
{
    int *p = data;
    if (p != 0) {
        if (p != 0) {
#ifdef __LP64__
            f53385e(lom_vec_destroy(p, (void (*)(void *))&g_51bc30), eng_dbg_file, 0x3f6, 0);
#else
            int *base = (int *)lom_vec_base(p);
            vec_dtor(p, lom_vec_size(p), lom_vec_count(p), (void *)&g_51bc30);
            if (base != 0)
                f53385e(base, eng_dbg_file, 0x3f6, 0);
#endif
        }
        data = 0;
        cap = 0;
        cnt = 0;
    }
}
