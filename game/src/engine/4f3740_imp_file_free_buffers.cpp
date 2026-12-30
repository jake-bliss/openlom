#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
struct G10T4 {
    unsigned short lo : 8;
    unsigned short hi : 8;
#ifndef __LP64__
    void *p4;
#endif
    char lom_gap_0[14]; void *p8;
    void *pc;
    void imp_file_free_buffers();
};
void G10T4::imp_file_free_buffers()
{
    unsigned short f = *(unsigned short *)this;
    if (!(f & 8) && (f & 0x10)) {
        if (pc != 0)
            eng_dbg_free(pc, str_storm_h_path_newerstorm, 0x3f6, 0);
        if (hi && p8 != 0)
            eng_dbg_free(p8, str_storm_h_path_newerstorm, 0x3f6, 0);
    }
}
