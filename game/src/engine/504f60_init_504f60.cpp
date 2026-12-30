#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap6810.h"

#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathA(unsigned long, char *);
#include "../../include/lom/direct.h"
#ifdef __LP64__
extern "C" void __cdecl f53a790(char *h);
#else
extern "C" void __cdecl f53a790(int h);
#endif
struct __attribute__((aligned(8))) G10Fq {
    char p[0x4d488];
    char lom_gap_0[27232]; int slot[8];
    char path[0x104];
#ifdef __LP64__
    char *f505110(int i, int j) __asm__("__ZN4E4Fn19save_temp_file_pathEii");
#else
    int f505110(int i, int j);
#endif
    void init_504f60();
};
void G10Fq::init_504f60()
{
    if (GetTempPathA(0x104, path) == 0)
        path[0] = 0;
    for (int k = 0; k < 8; k++)
        slot[((lom_cm(lom_offmap6810_v, lom_offmap6810_s, 6810, 316552 + lom_ix(k) * 4) - 343784) / 4)] = 0;
    for (int i = 0; i < 8; i++) {
        if (i != 0)
            f53a790(f505110(i, -1));
    }
}
