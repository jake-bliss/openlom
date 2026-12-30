#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G8Tn.h"
struct K4bb100 {
    void m(lom_iptr) __asm__("__lom_abi_d4c53a94e1");
};
struct __attribute__((aligned(8))) T4bb100 : G8Tn {
    char p[0x1c64];
    char lom_gap_0[740]; K4bb100 k;
    void army_helper_4bb100(lom_iptr a);
};
void T4bb100::army_helper_4bb100(lom_iptr a)
{
    if (player_is_local())
        k.m(a);
}
