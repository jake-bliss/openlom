#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CUi::tooltip_reset()
{
    f30 = -1;
    f34 = -1;
    f38 = 0;
    G4CRc t;
    G4CRc *r = ((G4CBox *)((char *)this + (176)))->widget_get_rect(&t);
    ((G4CClip *)((char *)this + (16)))->dirty_region_add_rect(*r);
}
