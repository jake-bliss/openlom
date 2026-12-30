#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern void __stdcall f470480(int) __asm__("__Z19snet_on_player_joini");
extern void __stdcall f4704a0(int *) __asm__("__Z20snet_on_player_leavePi");
void J1Sigs2::f46fc50(const char *name)
{
    char *b = (char *)this;
    strncpy(b + (240), name, 0x1d);
    b[(269)] = 0;
    d4 = 1;
    f36c = 0;
    f120 = 1;
    f390 = ((J1SessBase *)this)->net_local_computer_id();
    d0 = 1;
    *(int *)(b + (16)) = f2c4;
    *(int *)(b + (20)) = 1;
    *(int *)(b + (49)) = 0;
    strncpy(b + (24), b + (276), 0x17);
    b[(47)] = 0;
    f100 = 0;
    f533876(2, (void *)f470480);
    f533876(3, (void *)f4704a0);
    ((J1Net3 *)&g_5cd358)->f4b6520(1);
    s6();
    ((J1SessBase *)this)->f4b8b80();
}
