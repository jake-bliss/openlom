#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void(__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl f427af0(void) __asm__("__Z20art_pool_static_dtorv");
void art_pool_atexit(void)
{
    atexit(f427af0);
}
