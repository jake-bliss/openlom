#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G8Tn.h"
struct K4bb120 {
    void m(lom_iptr) __asm__("__lom_abi_d6956b17c9");
};
struct __attribute__((aligned(8))) T4bb120 : G8Tn {
    char p[0x1c64];
    char lom_gap_0[740]; K4bb120 k;
    void army_helper_4bb120(lom_iptr a);
};
void T4bb120::army_helper_4bb120(lom_iptr a)
{
    if (player_is_local())
        k.m(a);
}
