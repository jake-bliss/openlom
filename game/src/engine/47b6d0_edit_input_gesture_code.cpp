#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/rnstate.h"
#ifdef __LP64__
int G4CRn::edit_input_gesture_code()
{
    LomRnState *w = (LomRnState *)this;
    int st = w->cur;
    w->a = 5;
    w->b = 5;
    switch (st) {
    case 2: {
        int o = w->s[0].time;
        int v;
        w->a = 0;
        w->b = 2;
        if (o != 0) {
            v = w->s[2].time - o;
        } else {
            v = 0;
            w->s[0] = w->s[2];
        }
        return v < 500 ? 1 : 5;
    }
    case 3: {
        int o = w->s[1].time;
        int v;
        w->a = 1;
        w->b = 3;
        if (o != 0) {
            v = w->s[3].time - o;
        } else {
            v = 0;
            w->s[1] = w->s[3];
        }
        return v < 500 ? 2 : 6;
    }
    case 4: {
        int f = w->prev;
        if (f == 0) {
            w->a = 0;
            return 3;
        }
        return f != 1 ? 7 : 4;
    }
    }
    return 0;
}
#else
int G4CRn::edit_input_gesture_code()
{
    int st = PF(this, int, 0x80);
    PF(this, int, 0x84) = 5;
    PF(this, int, 0x88) = 5;
    switch (st) {
    case 2: {
        int o = PF(this, int, 4);
        int v;
        PF(this, int, 0x84) = 0;
        PF(this, int, 0x88) = 2;
        if (o != 0) {
            v = PF(this, int, 0x2c) - o;
        } else {
            v = 0;
            PF(this, G4CS5, 4) = PF(this, G4CS5, 0x2c);
        }
        return v < 500 ? 1 : 5;
    }
    case 3: {
        int o = PF(this, int, 0x18);
        int v;
        PF(this, int, 0x84) = 1;
        PF(this, int, 0x88) = 3;
        if (o != 0) {
            v = PF(this, int, 0x40) - o;
        } else {
            v = 0;
            PF(this, G4CS5, 0x18) = PF(this, G4CS5, 0x40);
        }
        return v < 500 ? 2 : 6;
    }
    case 4: {
        int f = PF(this, int, 0x7c);
        if (f == 0) {
            PF(this, int, 0x84) = 0;
            return 3;
        }
        return f != 1 ? 7 : 4;
    }
    }
    return 0;
}
#endif
