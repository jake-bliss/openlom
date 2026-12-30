#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g10ds.h"
extern char str_storm_h_path_newerstorm[];
void free_slot_4f5410(G10Ds **pp) __asm__("__Z16free_slot_4f5410PP5G10Fs");
void free_slot_4f5410(G10Ds **pp)
{
    G10Ds *p = *pp;
    if (p != 0) {
        p->obj_destroy_4f5300();
        eng_dbg_free(p, str_storm_h_path_newerstorm, 0x3eb, 0);
        *pp = 0;
    }
}
