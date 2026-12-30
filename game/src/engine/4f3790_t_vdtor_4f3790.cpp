#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void __stdcall f4f3740() __asm__("__ZN5G10T421imp_file_free_buffersEv");
struct G10T5 {
    char fl;
    char pad[3];
    void *p4;
    void t_vdtor_4f3790();
};
void G10T5::t_vdtor_4f3790()
{
    if (fl & 1) {
        int *a = (int *)p4;
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f4f3740);
            if (b != 0)
                eng_dbg_free(b, str_storm_h_path_newerstorm, 0x3f6, 0);
        }
    }
}
