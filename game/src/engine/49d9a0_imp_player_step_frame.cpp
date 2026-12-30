#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6TB(p) (((G6ImpEnt *)(p))->tb)
#else
#define G6TB(p) ((p)->tb)
#endif
int G6Sw::imp_player_step_frame()
{
    int r = 0;
    if (sk.src && ((G6Mp *)sk.src)->o) {
        G6Rr *rec = ((G6Mp *)sk.src)->imp_seq_get_record(a4);
        if (rec == 0)
            return r;
        G6Fr *old = a1c;
        int cnt = imp_player_frame_count();
        int oc = ac;
        lom_cst(8, &(ac),  (oc + 1));
        switch (rec->t & 7) {
        case 1:
        case 2:
            if (ac == cnt) {
                lom_cst(8, &(ac),  (cnt - 1));
                r = 1;
            }
            break;
        case 0:
        case 3:
        case 4:
            if (ac >= cnt) {
                lom_cst(8, &(ac),  (0));
                r = 1;
            }
            break;
        }
        a1c = (G6Fr *)((G6Mp *)sk.src)->imp_seq_get_frame(a4, f49dcf0(a10, a14), ac, &a28);
        if (oc == ac && old == a1c)
            return r;
        a2c |= 1;
        return r;
    }
    a1c = 0;
    lom_cst(8, &(ac),  (0));
    return r;
}
