#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/rnstate.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
int G4CRn::edit_input_handle_mouse(unsigned m, int x, int y)
{
    LomRnState *w = (LomRnState *)this;
    if (w->on == 0)
        return 0;
    int k = -1;
    if ((char)g_5a7c74 == 6 && (g_5a7c74 & 0x100) == 0) {
        switch (m) {
        case 0x201: k = 0; break;
        case 0x204: k = 1; break;
        case 0x202: k = 2; break;
        case 0x205: k = 3; break;
        case 0x200: k = 4; break;
        }
        if (k < 0)
            return 0;
        if (w->cur != 4)
            w->prev = w->cur;
        w->cur = k;
        w->s[k].cell = g_5ae958.f4a61e0(x, y);
        int id = g_5ae958.f4a6e60(x, y);
        int *e = g_5aa12c.f482ac0(id, 7);
        if (e != 0) {
            e = g_5aa12c.f482ac0(id, 7);
            if (e != 0)
                id = lom_cld(8, &(e[(34)]));
        }
        w->s[k].id = id;
        w->s[k].x = x;
        w->s[k].y = y;
        w->s[k].time = GetTickCount();
        if (edit_input_gesture_code() != 0)
            game_script_vm->f4d05e0(g_5a7c74, LOM_GPAY(g_5a7c78));
        return 1;
    }
    return ((G4CRs *)&g_584ae8)->f47b920(m, x, y);
}
#else
int G4CRn::edit_input_handle_mouse(unsigned m, int x, int y)
{
    if (PF(this, int, 0) == 0)
        return 0;
    int k = -1;
    if ((char)g_5a7c74 == 6 && (g_5a7c74 & 0x100) == 0) {
        switch (m) {
        case 0x201: k = 0; break;
        case 0x204: k = 1; break;
        case 0x202: k = 2; break;
        case 0x205: k = 3; break;
        case 0x200: k = 4; break;
        }
        if (k < 0)
            return 0;
        if (PF(this, int, 0x80) != 4)
            PF(this, int, 0x7c) = PF(this, int, 0x80);
        PF(this, int, 0x80) = k;
        PF(this, int, k * 0x14 + 0x10) = g_5ae958.f4a61e0(x, y);
        int id = g_5ae958.f4a6e60(x, y);
        int *e = g_5aa12c.f482ac0(id, 7);
        if (e != 0) {
            e = g_5aa12c.f482ac0(id, 7);
            if (e != 0)
                id = e[0x11];
        }
        PF(this, int, (k + 1) * 0x14) = id;
        PF(this, int, k * 0x14 + 8) = x;
        PF(this, int, k * 0x14 + 0xc) = y;
        PF(this, int, k * 0x14 + 4) = GetTickCount();
        if (edit_input_gesture_code() != 0)
            game_script_vm->f4d05e0(g_5a7c74, LOM_GPAY(g_5a7c78));
        return 1;
    }
    return ((G4CRs *)&g_584ae8)->f47b920(m, x, y);
}
#endif
