#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char g_51bc30[] __asm__("__Z7op_noopP10GameScript");
void __stdcall vec_dtor(void *p, int size, int count, void *d) __asm__("_lom_crt_ehvec_dtor");
void G8Pa::ptr_array_free()
{
    if (data != 0) {
        int i = 0;
        if (0 < cnt) {
            do {
                int *p = ptr_array_at(i);
                if (p != 0)
#ifdef __LP64__
                    *(char **)p = 0;
#else
                    ((G8Is *)p)->f52c720(0);
#endif
                i++;
            } while (i < cnt);
        }
        if (data != 0) {
#ifdef __LP64__
            int *base = (int *)lom_vec_base(data);
            vec_dtor(data, lom_vec_size(data), lom_vec_count(data), (void *)&g_51bc30);
#else
            int *base = data - 1;
            vec_dtor(data, 4, *base, (void *)&g_51bc30);
#endif
            if (base != 0)
                f53385e(base, eng_dbg_file, 0x3f6, 0);
        }
        data = 0;
        lom_cst(8, &(cap),  (0));
        lom_cst(8, &(cnt),  (0));
    }
}
