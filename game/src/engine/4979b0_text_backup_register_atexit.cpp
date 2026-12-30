#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void (__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl f4979c0(void) __asm__("__Z23text_backup_static_dtorv");
void text_backup_register_atexit()
{
    atexit(f4979c0);
}
