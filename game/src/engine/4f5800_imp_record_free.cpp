#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10Sk2 {
    char p[0x114];
    char *base;
    char ***sp;
    int f4f5690(int i) __asm__("__ZN6G10Sk215stk_push_4f5690Ei");
};
extern int g_584ad0;
void f4f58d0();
#if 0
struct G10Fr {
    char p[8];
    int i4;
    char p2[0xc];
    G10Sk2 *pc;
#define G10_A8 16
#else
struct G10Fr {
    char p[4];
    char lom_gap_0[4]; int i4;
    char lom_gap_1[4]; char p2[4];
    G10Sk2 *pc;
#define G10_A8 8
#endif
    void imp_record_free();
    void f4f58d0() __asm__("__Z16imp_free_scratchv");
};
extern "C" void __cdecl f4f5170(void *) __asm__("__Z13imp_free_dataPPt");
void G10Fr::imp_record_free()
{
    f4f5170((char *)this + (16));
    if (--g_584ad0 == 0)
        f4f58d0();
    pc->f4f5690(i4);
    i4 = -1;
}
