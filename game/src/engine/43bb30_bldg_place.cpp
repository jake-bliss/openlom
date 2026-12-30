#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
extern char player_table[];
extern int local_player_record_index;
extern Rec1k g_rec_5a8078[];
extern int g_5af134;
struct Gt {
    char *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct O {
    void a(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void b(int, int, int, int, int) __asm__("__ZN4E2Ip15imp_draw_49cd80Ejjiii");
    int imp_player_frame_count() __asm__("__ZN4G6Sw22imp_player_frame_countEv");
    void imp_player_step_frame() __asm__("__ZN4G6Sw21imp_player_step_frameEv");
};
struct Self {
    virtual void vp_();
};
struct BldgC : Self {
    virtual int vslot5(int x, int y, int z);
};
int BldgC::vslot5(int x, int y, int z)
{
    if (!PF(this, O *, 88))
        return 0;
    int sh = PF(this, int, 56);
#ifdef __LP64__
    sh = ((Cell *)PF(((Gt *)this)->map_get(), char *, 152))[sh].vis;
#else
    sh = *(short *)(PF(((Gt *)this)->map_get(), char *, 0x54) + 2 + sh * 8);
#endif
    int r;
    if (sh > PF(((Gt *)this)->map_get(), int, 136)) {
        r = 0;
        lom_cst(8, &(PF(this, int, 40)),  (1000));
    } else {
        r = (sh <= 0) + 1;
    }
    if (r == 0) {
#ifdef __LP64__
        if (PF(this, ArmyUnit *, 144) != 0 && (((Entity *)PF(this, ArmyUnit *, 144))->flags & 0x200) != 0) {
#else
        if (PF(this, ArmyUnit *, 0x48) != 0 && (PF(PF(this, ArmyUnit *, 0x48), unsigned, 0x30) & 0x200) != 0) {
#endif
            PF(this, ArmyUnit *, 144)->army_tu_4166d0(x, y);
            return 1;
        }
    } else {
        PF(this, O *, 88)->a(PF(this, unsigned char, 160));
        PF(this, O *, 88)->b(x, y, PF(this, int, 112), 1, r);
        lom_cst(8, &(PF(this, int, 40)),  (x));
        lom_cst(8, &(PF(this, int, 48)),  (y));
        if (g_rec_5a8078[local_player_record_index].state != 6 || (PF(this, unsigned char, 96) & 2) != 0
#ifdef __LP64__
            || (PF(this, ArmyUnit *, 144) != 0 && (((Entity *)PF(this, ArmyUnit *, 144))->flags & 0x20) != 0)) {
#else
            || (PF(this, ArmyUnit *, 0x48) != 0 && (PF(PF(this, ArmyUnit *, 0x48), unsigned char, 0x30) & 0x20) != 0)) {
#endif
            if (PF(this, int, 176) == 0xd) {
                int pi = PF(this, int, 152);
                char *pl;
                if (pi < 0 || pi >= 0x10)
                    pl = 0;
                else
                    pl = (char *)&player_table + ((lom_ix(pi * 0x1d84) - 0) / 7556 * 8384 + 0);
                if (pl != 0 && PF(pl, O *, 80) != 0) {
                    int len = PF(pl, O *, 80)->imp_player_frame_count();
                    if (len > 0) {
                        int t = (PF(this, int, 80) + g_5af134) % len;
                        PF(pl, O *, 80)->a((PF(this, unsigned char, 96) & 2) == 0);
                        lom_cst(8, &((*(int *)((char *)((*(int * *)((char *)(pl) + (80)))) + (24)))),  (t - 1));
                        PF(pl, O *, 80)->imp_player_step_frame();
                        PF(pl, O *, 80)->b(PF(pl, int, 5904) + x, PF(pl, int, 5908) + y, -1, 0, 2);
                    }
                }
            }
            if (PF(this, ArmyUnit *, 144) != 0)
                PF(this, ArmyUnit *, 144)->army_tu_4166d0(x, y);
        }
    }
    return 1;
}

__asm__(".weak_definition __ZTV5BldgC");
