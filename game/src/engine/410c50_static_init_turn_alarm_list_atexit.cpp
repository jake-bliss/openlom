#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void (__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl f410c60(void) __asm__("__Z27static_dtor_turn_alarm_listv");
void static_init_turn_alarm_list_atexit()
{
    atexit(f410c60);
}
