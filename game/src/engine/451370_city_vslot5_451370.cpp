#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4City6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN4City7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4City7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN4City7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN4City7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN4City7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN4City7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
extern char g_rec_5af194[];
#ifdef __LP64__
extern char player_table[];
#define PLAYER_BASE ((char *)&player_table)
#else
#define PLAYER_BASE g_rec_5af194
#endif
extern int g_5af134;
struct City : S12City {
    virtual int vslot5(int a, int b, int c);
};
int City::vslot5(int a, int b, int c)
{LOM_UNSHIFTED("src/eng/451370_city_vslot5_451370.cpp: view parted base: T:S12City@src/eng/451370_city_vslot5_451370.cpp + 0x0 as T:Entity@src/eng/451370_city_vslot5_451370.cpp");
    int r;
    lom_iptr s;
    char *p;
    S12Sub2 *w = PF(this, S12Sub2 *, 88);
    if (w == 0)
        return 0;
    int idx = map_get()->f54[this->location].b;
    if (idx > map_get()->f4c) {
        r = 0;
        lom_cst(8, &(PF(this, int, 40)),  (1000));
    } else {
        r = (idx <= 0) + 1;
    }
    if (r == 0) {
        Entity *e = this->city_army;
        if (e && (e->flags & 0x200))
            ((S12City *)e)->f4166d0(a, b);
        return 1;
    }
    w->f49cd80(a, b, PF(this, int, 112), 1, r);
    lom_cst(8, &(PF(this, int, 40)),  (a));
    lom_cst(8, &(PF(this, int, 48)),  (b));
    if (g_rec_5a8078[local_player_record_index].state == 6 && (PF(this, unsigned char, 96) & 2) == 0) {
        Entity *e = this->city_army;
        if (e == 0 || (e->flags & 0x20) == 0)
            return 1;
    }
    if (PF(this, int, 304) > 0) {
        s = LOM_LINKINT(get_link());
        if (s >= 0 && s < 16)
            p = PLAYER_BASE + ( ( lom_ix ( s * 0x1d84) - 0 ) / 7556 * 8384 + 0 ) ;
        else
            p = 0;
        if (p && PF(p, S12Sub2 *, 80)) {
            int n = PF(p, S12Sub2 *, 80)->imp_player_frame_count();
            if (n > 0) {
                int t = (this->id + g_5af134) % n;
                PF(p, S12Sub2 *, 80)->imp_player_set_sequence((PF(this, unsigned char, 96) & 2) ? 0 : 1);
                lom_cst(8, &((*(S12Sub2 * *)((char *)(p) + (80)))->f0c),  (t - 1));
                PF(p, S12Sub2 *, 80)->imp_player_step_frame();
                PF(p, S12Sub2 *, 80)->f49cd80(PF(p, int, 5904) + a, PF(p, int, 5908) + b, -1, 0, 2);
            }
        }
    }
    S12City *t = PF(this, S12City *, 136);
    if (t)
        t->f4166d0(a, b);
    return 1;
}

__asm__(".weak_definition __ZTV4City");
