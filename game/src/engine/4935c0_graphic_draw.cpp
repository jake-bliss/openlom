#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Imp::graphic_draw(G6Pl *o, int a2, int a3, int a4, int a5)
{
    int sg;
    int buf[2];
    switch (kind) {
    case 4: {
        void *q = p;
        G6Pl *pl = *(G6Pl **)q;
        if (pl == 0)
            break;
        sg = (pl->flags & 0x10) ? 1 : -1;
        if (sg >= 0)
            o->f496880(q, a2, a3, 0, sg);
        else
            o->f496340(q, a2, a3, 0);
        if (a4 < 0)
            break;
        o->f495640(q, a2, a3, a4, 0, sg, a5);
        break;
    }
    case 3:
        ((G6C3 *)p)->button_draw(o, a2, a3);
        break;
    case 7:
        ((G6C3 *)p)->edit_box_draw(o, a2, a3);
        break;
    case 9:
        ((G6C3 *)p)->f4eba40(o, a2, a3);
        break;
    case 10:
        ((G6C3 *)p)->f430730(o, a2, a3);
        break;
    case 11:
        ((G6C3 *)p)->f46bad0(o, a2, a3);
        break;
    case 12:
        ((G6C3 *)p)->ui_selection_box_draw(o, a2, a3);
        break;
    case 14: {
        int *xy = ((G6Adv *)p)->f49cc80(buf);
        ((G6Adv *)p)->imp_player_blit(o, a2 + xy[0], a3 + xy[1], a4, a5);
        break;
    }
    case 15:
        ((G6Sc *)p)->crop_draw(o, a2, a3, a4, a5);
        break;
    case 16:
        ((G6Sd *)p)->remap_draw(LOM_PARG(o), a2, a3, a4, a5);
        break;
    default:
        return 0;
    }
    return 1;
}
