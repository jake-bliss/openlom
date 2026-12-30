#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CClip::dirty_region_add_rect(G4CRc r)
{
    if (r.l < cl)
        r.l = cl;
    if (r.t < ct)
        r.t = ct;
    if (r.r >= cr)
        r.r = cr;
    if (r.b >= cb)
        r.b = cb;
    if (r.l <= r.r && r.t <= r.b)
        return dirty_region_merge_rect(r);
    return 1;
}
