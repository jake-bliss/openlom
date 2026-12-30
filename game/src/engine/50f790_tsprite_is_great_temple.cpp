#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) Td50f790 {
    char p[0x24];
    char lom_gap_0[36]; int f24;
};
struct L50f790 {
    Td50f790 *m(int) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern L50f790 g_5cd304;
struct __attribute__((aligned(8))) T50f790 {
    char p[0x48];
    char lom_gap_0[72]; int f48;
    int tsprite_is_great_temple();
};
int T50f790::tsprite_is_great_temple()
{
    Td50f790 *d = g_5cd304.m(f48);
    if (d == 0)
        return 0;
    return d->f24;
}
