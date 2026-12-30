#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern void __stdcall f539eb0(void *, int, int, void (__cdecl *)());
extern void __cdecl d1_4f5770() __asm__("__ZN1DD1Ev");
extern char str_storm_h_path_newerstorm[];
struct D1Vd {
    void f4f5770() __asm__("__ZN1DD1Ev");
    void *vdtor_4f5560(unsigned fl);
};
void *D1Vd::vdtor_4f5560(unsigned fl)
{
    int *q = (int *)lom_vec_base(this);
    if (fl & 2) {
#ifdef __LP64__
        eng_dbg_free(lom_vec_destroy(this, (void (*)(void *))d1_4f5770), str_storm_h_path_newerstorm, 0x3f6, 0);
#else
        f539eb0(this, 0x20, lom_vec_count(this), d1_4f5770);
        if (q != 0)
            eng_dbg_free(q, str_storm_h_path_newerstorm, 0x3f6, 0);
#endif
        return this;
    }
    f4f5770();
    if (fl & 1) {
        if (this != 0)
            eng_dbg_free(this, str_storm_h_path_newerstorm, 0x3eb, 0);
    }
    return this;
}
