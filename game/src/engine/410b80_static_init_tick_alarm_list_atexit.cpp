#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void (__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl f410b90(void) __asm__("__Z27static_dtor_tick_alarm_listv");
void static_init_tick_alarm_list_atexit()
{
    atexit(f410b90);
}
