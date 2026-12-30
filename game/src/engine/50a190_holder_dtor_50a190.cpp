#include "../../include/lom/unit.h"
struct G11HA {
    G11HA();
    ~G11HA() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    char p[0x64];
};
struct __attribute__((aligned(8))) G11HB {
    G11HB();
    ~G11HB() __asm__("__lom_thisret___ZN4G8Hp7f4bede0Ev");
    char p[8];
char lom_gap_0[8]; };
struct __attribute__((aligned(8))) G11Hd {
    int f0; int  f4; int  f8; int  fc; int  f10; int  f14;
    G11HA a;
    G11HB b;
    int f84;
    G11Hd();
    ~G11Hd();
    void f50a4b0() __asm__("__ZN5G11Hd23treaty_release_promisesEv");
};
G11Hd::~G11Hd()
{
    f50a4b0();
}
