#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g9ring.h"
#include "../../include/lom/types/c_g2bnet.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct G11Sb2 { int path_job_has_request() __asm__("__ZN5G4CL120path_job_has_requestEv"); int path_job_has_result() __asm__("__ZN5G4CL219path_job_has_resultEv"); };
struct G11Sd { int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv"); };
struct G11Se { int barter_is_active() __asm__("__ZN9G2aBarter16barter_is_activeEv"); };
extern G11Se g_584cd4;
struct __attribute__((aligned(8))) G11Any {
    char pad0[0x25644];
    char lom_gap_0[1764]; G11Sd d;
    char pad1[0x47f00 - 0x25645];
    char lom_gap_1[24932]; G11Sb2 b;
    char pad2[0x47f68 - 0x47f01];
    char lom_gap_2[40]; int w47f68;
    char pad3[0x483f4 - 0x47f6c];
    char lom_gap_3[356]; G2BNet c;
    char pad4[0x4850c - 0x483f5];
    char lom_gap_4[32]; int w4850c;
    char lom_gap_5[4]; int w48510;
    char lom_gap_6[4]; char pad5[0x487dc - 0x48514];
    char lom_gap_7[16]; G9Ring a;
    int any_51b9b0();
};
int G11Any::any_51b9b0()
{
#ifdef __LP64__
    int t0 = a.ring_queue_count(), t1 = b.path_job_has_request(), t2 = b.path_job_has_result(), t3 = w47f68, t4 = c.f4378f0(), t5 = w48510, t6 = w4850c, t7 = g_584cd4.barter_is_active(), t8 = d.f484e10();
    int m = (t0 != 0) | (t1 != 0) << 1 | (t2 != 0) << 2 | (t3 != 0) << 3 | (t4 != 0) << 4 | (t5 != 0) << 5 | (t6 != 0) << 6 | (t7 != 0) << 7 | (t8 != 0) << 8;
    static int lom_lm = -1;
    if (m != lom_lm) {
        lom_lm = m;
        lom_dbg_tn("Zany", m, t3, t5, t6);
    }
    return m != 0;
#else
    return a.ring_queue_count() || b.path_job_has_request() || b.path_job_has_result() || w47f68 || c.f4378f0() || w48510 || w4850c || g_584cd4.barter_is_active() || d.f484e10();
#endif
}
