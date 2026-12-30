#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char sprite_zoom_mode[];
extern char g_55d6d0[];
int G8Tn::f4bb660()
{
    if (G2C(int, 5896) < 0) {
        unsigned char *p = f523350(*(int *)&sprite_zoom_mode);
        if (p == 0)
            return -1;
        G8Ls l;
        l.f49dd20(g_55d6d0);
        int id = ((G8Im *)&imp_table)->graphic_new_imp(LOM_P2I(p), &l);
        G2C(int, 5896) = id;
        G2C(int, 5900) = *(int *)&sprite_zoom_mode;
        G8Ob *o = ((G8Im *)&imp_table)->graphic_get_imp(id);
        if (o != 0) {
            o->f49ab90(1);
            return G2C(int, 5896);
        }
    } else {
        if (G2C(int, 5900) == *(int *)&sprite_zoom_mode)
            return G2C(int, 5896);
        unsigned char *p = f523350(*(int *)&sprite_zoom_mode);
        if (p == 0)
            return -1;
        G8Ob *o = ((G8Im *)&imp_table)->graphic_get_imp(G2C(int, 5896));
        if (o == 0)
            return -1;
        if (o->f49b450(p, 0) == 0)
            return -1;
        G2C(int, 5900) = *(int *)&sprite_zoom_mode;
        ((G8Ra *)&g_res)->f4f6670(o);
    }
    return G2C(int, 5896);
}
