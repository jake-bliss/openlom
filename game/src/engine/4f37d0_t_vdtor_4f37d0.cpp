#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void __stdcall f4f3790() __asm__("__ZN5G10T514t_vdtor_4f3790Ev");
struct G10T6 {
    unsigned short lo : 8;
    unsigned short hi : 8;
    char pad2[10];
    void *pc;
    void t_vdtor_4f37d0();
};
void G10T6::t_vdtor_4f37d0()
{
    if (hi & 0x20) {
        int *a = (int *)pc;
        if (a != 0) {
            int *b = (int *)lom_vec_base(a);
            f539eb0(a, lom_vec_size(a), lom_vec_count(a), f4f3790);
            if (b != 0)
                eng_dbg_free(b, str_storm_h_path_newerstorm, 0x3f6, 0);
        }
    }
}
