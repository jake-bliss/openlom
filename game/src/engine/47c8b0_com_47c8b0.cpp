#include "../../include/lom/unit.h"
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
#include "../../include/lom/game/interface/ui_sound.h"
#define g_585408 g5_unused_585408
#include "../../include/lom/game/net/net_ui_packet.h"
#undef g_585408
void G4CCom::f47c8b0()
{
    G4CRcv r;
    G4CPkS m;
    if (ev != 0) {
        while (path_job_take_result(&r) != 0) {
            G4CEn *e = f485080(r.id, 0x2f);
            if (e != 0) {
                if ((r.fl & 1) != 0)
                    return;
                if (r.e == e->f1c && (e->f30 & 2) != 0) {
                    ((G5PktInit *)&m)->f48cc70(0xd);
                    m.w15 = r.id;
                    m.w19 = r.a;
                    m.w1d = r.b;
                    m.w21 = r.n;
                    m.w25 = r.e;
                    m.w29 = r.f;
                    m.w2d = r.g;
                    m.w31 = r.h;
                    m.w35 = r.i;
                    if (0 < r.n)
                        memcpy((char *)&m + 0x39, r.data, r.n);
                    f480850(&m);
                }
            }
        }
    }
}
