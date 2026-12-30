#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void(__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl h43d930(void) __asm__("__Z14bldg_tu_43d930v");
void building_record_register_atexit(void)
{
    atexit(h43d930);
}
