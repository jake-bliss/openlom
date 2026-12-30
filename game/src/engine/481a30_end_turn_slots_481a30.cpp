#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_G8Tn.h"
#ifdef __LP64__
extern int local_player_record_index;
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct G5Gs83 {
    void end_turn_slots_481a30(int x);
    int f4ef340() __asm__("__ZN4E3Qu16spell_queue_pumpEv");
};
struct G5Sl : G8Tn { void f4bb0c0(int x) __asm__("__ZN4G8Tn7f4bb0c0Ei"); void f4bb0e0(int x) __asm__("__ZN4G8Tn7f4bb0e0Ei"); };
void G5Gs83::end_turn_slots_481a30(int x)
{
    if (g_rec_5a8078[local_player_record_index].state == 3) {
        int a = *(int *)((char *)this + (2712));
        char *pa;
        if (a < 0 || a >= 0x10)
            pa = 0;
        else
            pa = (char *)this + (32256) + ((lom_ix(a * 0x1d84) - 0) / 7556 * 8384 + 0);
        int b = *(int *)((char *)this + (5128));
        char *pb;
        if (b < 0 || b >= 0x10)
            pb = 0;
        else
            pb = (char *)this + (32256) + ((lom_ix(b * 0x1d84) - 0) / 7556 * 8384 + 0);
        if (pa != 0 && pb != 0) {
            if ((*(unsigned char *)(pa + (5920)) & 2) != 0)
                ((G5Sl *)pa)->f4bb0c0(x);
            if ((*(unsigned char *)(pb + (5920)) & 2) != 0) {
                ((G5Sl *)pb)->f4bb0c0(x);
                return;
            }
        }
    } else {
        int lom_ep = ((G5Gs83 *)((char *)lom_gv_5ccff4))->f4ef340();
        int c = *(int *)((char *)this + (166400));
        char *pc;
        if (c < 0 || c >= 0x10)
            pc = 0;
        else
            pc = (char *)this + (32256) + ((lom_ix(c * 0x1d84) - 0) / 7556 * 8384 + 0);
        unsigned lom_fl = *(unsigned char *)(pc + (5920));
#ifdef __LP64__
        lom_dbg_tn("Zes", c, lom_ep, lom_fl, ((G5Sl *)pc)->player_is_local());
#endif
        if (lom_ep == 0) {
            if ((lom_fl & 2) != 0) {
                if (((G5Sl *)pc)->player_is_local() != 0)
                    ((G5Sl *)pc)->f4bb0e0(x);
            }
        }
    }
}
#else
extern int local_player_record_index;
struct G5Gs83 {
    void end_turn_slots_481a30(int x);
    int f4ef340();
};
struct G5Sl { void f4bb0c0(int x); int player_is_local(); void f4bb0e0(int x); };
void G5Gs83::end_turn_slots_481a30(int x)
{
    if (g_rec_5a8078[local_player_record_index].state == 3) {
        int a = *(int *)((char *)this + 0x6a8);
        char *pa;
        if (a < 0 || a >= 0x10)
            pa = 0;
        else
            pa = (char *)this + 0x5068 + a * 0x1d84;
        int b = *(int *)((char *)this + 0xc84);
        char *pb;
        if (b < 0 || b >= 0x10)
            pb = 0;
        else
            pb = (char *)this + 0x5068 + b * 0x1d84;
        if (pa != 0 && pb != 0) {
            if ((*(unsigned char *)(pa + 0x15d8) & 2) != 0)
                ((G5Sl *)pa)->f4bb0c0(x);
            if ((*(unsigned char *)(pb + 0x15d8) & 2) != 0) {
                ((G5Sl *)pb)->f4bb0c0(x);
                return;
            }
        }
    } else {
        if (((G5Gs83 *)((char *)lom_gv_5ccff4))->f4ef340() == 0) {
            int c = *(int *)((char *)this + 0x228a8);
            char *pc;
            if (c < 0 || c >= 0x10)
                pc = 0;
            else
                pc = (char *)this + 0x5068 + c * 0x1d84;
            if ((*(unsigned char *)(pc + 0x15d8) & 2) != 0) {
                if (((G5Sl *)pc)->player_is_local() != 0)
                    ((G5Sl *)pc)->f4bb0e0(x);
            }
        }
    }
}
#endif
