#include "../../include/lom/unit.h"
extern "C" int __cdecl atexit(void (__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl f47e930() __asm__("__Z21follower_pool_destroyv");
void __cdecl follower_pool_register_atexit()
{
    atexit(f47e930);
}
