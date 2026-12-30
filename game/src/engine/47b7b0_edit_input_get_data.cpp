#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/rnstate.h"
#ifdef __LP64__
int G4CRn::edit_input_get_data(int k)
{
    int r = edit_input_gesture_code();
    LomRnState *w = (LomRnState *)this;
    if (r != 0) {
        switch (k) {
        case 0: return r;
        case 1: return w->s[w->a].id;
        case 2: return w->s[w->b].id;
        case 3: return w->s[4].id;
        case 4: return w->s[w->a].cell % map_grid_width;
        case 5: return w->s[w->a].cell / map_grid_width;
        case 6: return w->s[w->b].cell % map_grid_width;
        case 7: return w->s[w->b].cell / map_grid_width;
        case 8: return w->s[4].cell % map_grid_width;
        case 9: return w->s[4].cell / map_grid_width;
        case 10: return w->s[w->a].x;
        case 11: return w->s[w->a].y;
        case 12: return w->s[w->b].x;
        case 13: return w->s[w->b].y;
        case 14: return w->s[4].x;
        case 15: return w->s[4].y;
        }
    }
    return -1;
}
#else
int G4CRn::edit_input_get_data(int k)
{
    int r = edit_input_gesture_code();
    if (r != 0) {
        switch (k) {
        case 0: return r;
        case 1: return PF(this, int, PF(this, int, 0x84) * 0x14 + 0x14);
        case 2: return PF(this, int, PF(this, int, 0x88) * 0x14 + 0x14);
        case 3: return PF(this, int, 0x64);
        case 4: return PF(this, int, PF(this, int, 0x84) * 0x14 + 0x10) % map_grid_width;
        case 5: return PF(this, int, PF(this, int, 0x84) * 0x14 + 0x10) / map_grid_width;
        case 6: return PF(this, int, PF(this, int, 0x88) * 0x14 + 0x10) % map_grid_width;
        case 7: return PF(this, int, PF(this, int, 0x88) * 0x14 + 0x10) / map_grid_width;
        case 8: return PF(this, int, 0x60) % map_grid_width;
        case 9: return PF(this, int, 0x60) / map_grid_width;
        case 10: return PF(this, int, PF(this, int, 0x84) * 0x14 + 8);
        case 11: return PF(this, int, PF(this, int, 0x84) * 0x14 + 0xc);
        case 12: return PF(this, int, PF(this, int, 0x88) * 0x14 + 8);
        case 13: return PF(this, int, PF(this, int, 0x88) * 0x14 + 0xc);
        case 14: return PF(this, int, 0x58);
        case 15: return PF(this, int, 0x5c);
        }
    }
    return -1;
}
#endif
