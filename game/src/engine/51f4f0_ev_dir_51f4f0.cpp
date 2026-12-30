#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112};
#include "../../include/lom/maps/offmap16.h"

#include "../../include/lom/game/video/events_video.h"
#include "../../include/lom/lp64.h"
extern int ai_event_type;
extern int event_army;
struct __attribute__((aligned(8))) D2Fd {
    char p00[0x10];
    char lom_gap_0[16]; int f10[6];
    int f51d200(D2Sv *out, int k) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void ev_dir_51f4f0(int c);
char lom_gap_1[24]; };
void D2Fd::ev_dir_51f4f0(int c)
{
    D2Sv r;
    int k;
    switch (c) {
    case 5:
        k = 2;
        break;
    case 4:
        k = 1;
        break;
    case 1:
        k = 0;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    case 6:
        k = 5;
        break;
    default:
        return;
    }
    if (f51d200(&r, 0xb) != 0) {
        D2Vm *v = game_script_vm;
        event_army = -1;
        ai_event_type = k;
        D2Sv pv;
        pv.tag = 1;
        pv.i = lom_cld(lom_cnw(lom_cn0, 15, (char *)&(f10[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 16 + lom_ix(k) * 4) - 32) / 4)]) - (char *)(f10) + 32), &(f10[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 16 + lom_ix(k) * 4) - 32) / 4)]));
        if (v->sp != 0) {
            D2Sv *st = v->stack;
            int n = v->sp - 1;
            v->sp = n;
            st[n] = pv;
        } else {
            v->err = 3;
            v->f4d4550();
            v->err = 0;
            v->aux = 0;
        }
        game_script_vm->f4d09a0(r.tag, LOM_SVSTORED(r.i), -1);
    }
}
