#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/rnstate.h"
#ifdef __LP64__
void G4CB5::edit_input_enable()
{
    LomRnState *w = (LomRnState *)this;
    w->on = 1;
    w->prev = -1;
    w->cur = -1;
    for (int k = 0; k < 6; k++) {
        w->s[k].time = 0;
        w->s[k].x = -1;
        w->s[k].y = -1;
        w->s[k].cell = -1;
        w->s[k].id = -1;
    }
}
#else
void G4CB5::edit_input_enable()
{
    a = 1;
    f7c = -1;
    f80 = -1;
    int *p = &e[0][0] + 1;
    int n = 6;
    do {
        p[-1] = 0;
        p[0] = -1;
        p[1] = -1;
        p[2] = -1;
        p[3] = -1;
        p += 5;
        n--;
    } while (n != 0);
}
#endif
