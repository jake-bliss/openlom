#include "../../include/lom/unit.h"
extern int city_mod_memory_bytes;
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");
void __cdecl f4530e0(void *p) __asm__("__Z18city_release_chainP10ChainOwner");
struct __attribute__((aligned(8))) Obj28 {
    int d[9];
    char lom_gap_0[4]; int f24;
    Obj28()
    {
        city_mod_memory_bytes += 0x28;
        lom_cst(8, &(f24),  (0));
    }
    ~Obj28() { city_mod_memory_bytes -= 0x28; }
    int m452ce0(void *f) __asm__("__ZN7T452ce013city_mod_readEPv");
    int m452fc0(void *p) __asm__("__ZN9G2dModSrc12city_mod_addEP7G2dCity");
};
int __cdecl city_mod_list_read(void *p, void *f)
{
    if (p == 0)
        return 0;
    Obj28 o;
    int n;
    if (eng_fread(&n, 4, 1, f) != 1)
        return 0;
    f4530e0(p);
    for (int i = 0; i < n; i++) {
        if (!o.m452ce0(f))
            return 0;
        if (!o.m452fc0(p))
            return 0;
    }
    return 1;
}
