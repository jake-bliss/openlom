#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct __attribute__((aligned(8))) D2PumpB : D2Pump { void thunk_c6b0() __asm__("__Z22ai_advance_phase_thunkPv"); };
void D2Pump::f51bab0(int a)
{
    unsigned long t0 = GetTickCount();
    int done = D2CAM->f51b9b0();
#ifdef __LP64__
    lom_dbg_tn("Zpump", mode, done, a, 0);
#endif
    while (done == 0) {
        switch (mode) {
        case 0: f51c540(); break;
        case 1: f51bc40(); break;
        case 2: f51bcc0(); break;
        case 3: f51bc80(); break;
        case 4: f51c0e0(); break;
        case 5: ((D2PumpB *)this)->thunk_c6b0(); break;
        case 6: f51c0f0(); break;
        case 7: f51c5d0(); break;
        case 8: f51c480(); break;
        case 10: f51c1e0(); break;
        case 11: f51c220(); break;
        case 12: f51c260(); break;
        case 13: f51c2a0(); break;
        case 14: f51c2e0(); break;
        case 15: f51c320(); break;
        case 16: f51c440(); break;
        case 9:
        case 17: f51c610(); break;
        case 18: f51c650(); break;
        default: return;
        }
        if (GetTickCount() - t0 > 0xf)
            return;
        done = D2CAM->f51b9b0();
    }
}
