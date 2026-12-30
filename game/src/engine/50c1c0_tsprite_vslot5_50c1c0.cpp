#define LOM_BIND_0 __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_6 __asm__("__ZN7Holder66vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5Cls506vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN5Cls506vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN5Cls507vslot10El")
#define LOM_BIND_11 __asm__("__ZN5Cls507vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5Cls507vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5Cls507vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5Cls507vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5Cls507vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5Cls507vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/terrain_sprite.h"
#include "../../include/lom/lp64.h"
extern char g_rec_5af194[];
#ifdef __LP64__
extern char player_table[];
#define PLAYER_BASE ((char *)&player_table)
#else
#define PLAYER_BASE g_rec_5af194
#endif
extern int g_5af134;
struct Cls50 : S12Tsp {
    virtual int vslot5(int a, int b, int c);
};
int Cls50::vslot5(int a, int b, int c)
{
    int r;
    lom_iptr s;
    int bp;
    char *p;
    if (g_rec_5a8078[local_player_record_index].state == 6 && tspr(this).f54 < 0) {
        lom_cst(8, &(tspr(this).f14),  (1000));
        return 1;
    }
    r = c;
    if (c < 0) {
        int loc = tspr(this).location;
        int idx = map_get()->f54[loc].b;
        if (idx > map_get()->f4c) {
            r = 0;
            lom_cst(8, &(tspr(this).f14),  (1000));
        } else {
            r = (idx <= 0) + 1;
        }
    }
    if (r == 0) {
        Entity *e = PF(this, Entity *, 176);
        if (e && (e->flags & 0x200))
            ((S12Tsp *)e)->f4166d0(a, b);
        return 0;
    }
    f4f6890(a, b, r);
    if (g_rec_5a8078[local_player_record_index].state == 6 && (flags & 2) == 0) {
        Entity *e = PF(this, Entity *, 176);
        if (e == 0 || (e->flags & 0x20) == 0)
            return 1;
    }
    if ((signed char)tspr(this).f4c >= 0) {
        s = (signed char)tspr(this).f4c;
        bp = tspr(this).f4d;
    } else {
        s = LOM_P2I(get_link());
        bp = 5;
        if (tspr(this).f54 >= 0) {
            if (f50c7f0() == 0) {
                s = 0xf;
            } else if (f50c980() != 0) {
                bp = ((~flags & 0xff) >> 1) & 1;
            } else if (f50f790() != 0) {
                bp = ((~flags & 0xff) >> 1) & 1;
            } else if (PF(this, Entity *, 176) == 0) {
                s = -1;
            }
        } else {
            s = -1;
        }
    }
    if (s >= 0 && s < 16)
        p = PLAYER_BASE + ( ( lom_ix ( s * 0x1d84) - 0 ) / 7556 * 8384 + 0 ) ;
    else
        p = 0;
    if (p && PF(p, S12Sub2 *, 80)) {
        S12Sub2 *o = PF(p, S12Sub2 *, 80);
        int n = o->imp_player_frame_count();
        if (n > 0) {
            int t = (tspr(this).id + g_5af134) % n;
            o->imp_player_set_sequence(bp);
            lom_cst(8, &(o->f0c),  (t - 1));
            o->imp_player_step_frame();
            o->f49cd80(PF(p, int, 5904) + a, PF(p, int, 5908) + b, -1, 0, 2);
        }
    }
    if ((signed char)tspr(this).f4c < 0) {
        Entity *e = PF(this, Entity *, 176);
        if (e && p && bp != 5)
            ((S12Tsp *)e)->f4166d0(a, b);
    }
    return 1;
}

__asm__(".weak_definition __ZTV5Cls50");
