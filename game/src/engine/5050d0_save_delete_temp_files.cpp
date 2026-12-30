#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap6810.h"

#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern "C" void __cdecl f53a790(char *h);
#else
extern "C" void __cdecl f53a790(int h);
#endif
struct __attribute__((aligned(8))) G10Fr {
    char p[0x4d488];
    char lom_gap_0[27232]; int slot[8];
#ifdef __LP64__
    char *f505110(int i, int j) __asm__("__ZN4E4Fn19save_temp_file_pathEii");
#else
    int f505110(int i, int j);
#endif
    void save_delete_temp_files();
};
void G10Fr::save_delete_temp_files()
{
    for (int i = 0; i < 8; i++) {
        if (i != 0 && slot[((lom_cm(lom_offmap6810_v, lom_offmap6810_s, 6810, 316552 + lom_ix(i) * 4) - 343784) / 4)] != 0) {
            f53a790(f505110(i, -1));
            slot[((lom_cm(lom_offmap6810_v, lom_offmap6810_s, 6810, 316552 + lom_ix(i) * 4) - 343784) / 4)] = 0;
        }
    }
}
