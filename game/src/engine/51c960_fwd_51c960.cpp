#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_G11U.h"
struct G11R : G11U { };
struct __attribute__((aligned(8))) G11S {
    char pad[0x1c64];
    char lom_gap_0[740]; G11R r;
    int fwd_51c960(int);
};
int G11S::fwd_51c960(int a)
{
    return r.diplomacy_get_relationship(a);
}
