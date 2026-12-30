#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct G11Rs2 {
    int f0, f4, n;
    lom_iptr f0c, f10;
    int f14;
    lom_iptr f18, f1c, f20, f24;
    int f28, f2c, f30;
    lom_iptr f34, f38;
    int f3c;
    char q[0x154 - 0x40];
    lom_iptr f154;
    int f158;
    void f508b00() __asm__("__ZN5G11Rs12tileset_freeEv");
    G11Rs2 *tileset_ctor();
};
G11Rs2 *G11Rs2::tileset_ctor()
{
    f0c = 0;
    f18 = 0;
    f24 = 0;
    f34 = 0;
    f38 = 0;
    f1c = 0;
    f20 = 0;
    f10 = 0;
    f154 = 0;
    f158 = 0;
    f508b00();
    f3c = 0;
    return this;
}
