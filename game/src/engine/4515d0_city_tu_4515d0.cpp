#include "../../include/lom/unit.h"
struct Gen {
    int g(int a, int b, int c, int d) __asm__("__ZN9Rec58bArr23building_info_list_findEiiii");
};
extern Gen g_5cd310;
struct __attribute__((aligned(8))) T4515d0 {
    char p[0x74];
    char lom_gap_0[72]; int f74;
    char q[0x80 - 0x78];
    int f80;
    char r[0xd4 - 0x84];
    char lom_gap_1[20]; int tab[9][0x11];
    void city_tu_4515d0();
char lom_gap_2[612]; };
void T4515d0::city_tu_4515d0()
{
    for (int i = 0; i < 9; i++) {
        if (g_5cd310.g(f74, f80, i, tab[(((lom_ix(i) * 68 - 0) / 68 * 136 + 0) / 68)][0]) < 0)
            lom_cst(8, &(tab[(((lom_ix(i) * 68 - 0) / 68 * 136 + 0) / 68)][0]),  (0));
    }
}
