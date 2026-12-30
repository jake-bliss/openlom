#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void(__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl h443e10(void) __asm__("__Z15bldg_sub_579088v");
void building_info_register_atexit(void)
{
    atexit(h443e10);
}
