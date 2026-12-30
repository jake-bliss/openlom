#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Gst::army_apply_stealth_mode(int *p)
{
    G8Ent *e = f482ac0(*p, 0);
    if (e != 0 && e->f506340() != 0) {
        if ((LOM_UNSHIFTED("src/eng/4c1a30_army_apply_stealth_mode.cpp:6: []: object of unknown layout"), p[1]) == 1) {
            lom_cst(8, &(*(unsigned *)((char *)e + (96))),  (*(unsigned *)((char *)e + (96)) | 0x20000000));
            *(unsigned *)((char *)e + (2400)) = *(unsigned *)((char *)e + (2400)) | 0xffff;
            *(int *)((char *)e + (2408)) = 0;
            e->f506fb0(0);
            if (e->army_has_prisoners() != 0) {
                char *o = (char *)((G8Gst *)&g_5aa12c)->f482ac0(*(int *)((char *)e + (2376)), 0);
                if (o != 0) {
                    lom_cst(8, &(*(unsigned *)(o + (96))),  (*(unsigned *)(o + (96)) | 0x20000000));
                    *(int *)(o + (2400)) = *(int *)((char *)e + (2400));
                    *(int *)(o + (2408)) = 0;
                    return 1;
                }
            }
        } else if ((LOM_UNSHIFTED("src/eng/4c1a30_army_apply_stealth_mode.cpp:20: []: object of unknown layout"), p[1]) == 2) {
            lom_cst(8, &(*(unsigned *)((char *)e + (96))),  (*(unsigned *)((char *)e + (96)) & 0xdfffffff));
            *(int *)((char *)e + (2400)) = 0;
            if (e->army_has_prisoners() != 0) {
                char *o = (char *)((G8Gst *)&g_5aa12c)->f482ac0(*(int *)((char *)e + (2376)), 0);
                if (o != 0) {
                    *(int *)(o + (2400)) = 0;
                    lom_cst(8, &(*(unsigned *)(o + (96))),  (*(unsigned *)(o + (96)) & 0xdfffffff));
                }
            }
        }
        return 1;
    }
    return 0;
}
