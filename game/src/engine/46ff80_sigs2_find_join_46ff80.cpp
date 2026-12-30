#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/lp64.h"
int __stdcall f46fd80(int, const char *, int) __asm__("__Z14sigs_enum_portiPKci");
int J1Sigs2::f46ff80(int arg)
{
    int z = 0;
    modem_device_index = -1;
    g_58325c = z;
    f533882(LOM_P2I(f46fd80));
    if (modem_device_index >= z && f46fe60(modem_device_index)) {
        int h = a3b4[0];
        f3c8 = h;
        f2c4 = z;
        if (f533888(h, arg, 0, path, "JoiningPlayer", &f2c4)) {
            f470090(0);
            z = 1;
        } else {
            f2c4 = 0xffff;
        }
    }
    return z;
}
