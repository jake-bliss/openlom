#include "../../include/lom/unit.h"
#define SUB_E0 ((G11M *)((char *)this + 0xe0))
struct __attribute__((aligned(8))) G11M {
    char pad[0x6c];
    char lom_gap_0[60]; int n;
    char pad2[0x70];
#ifdef __LP64__
    void ai_plan_attack_reset() __asm__("__ZN4G8Cs20ai_plan_attack_resetEv");
#else
    int ai_plan_attack_reset();
#endif
    int clear6c_51bc00();
};
int G11M::clear6c_51bc00()
{
    n = 0;
#ifdef __LP64__
    ((G11M *)((char *)this + (296)))->ai_plan_attack_reset();
    return 0;
#else
    return SUB_E0->ai_plan_attack_reset();
#endif
}
