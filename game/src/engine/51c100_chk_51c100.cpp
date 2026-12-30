#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Se {
    char pad[8];
    unsigned char f;
    char pad2[0x88 - 9];
char lom_gap_0[16]; };
struct __attribute__((aligned(8))) G11Tb {
    char pad[0xd28];
    char lom_gap_0[72]; G11Se arr[16];
    char pad2[0x1d84 - 0xd28 - 16 * 0x88];
char lom_gap_1[500]; };
extern G11Tb player_table[16];
struct G11Obj {
    int f4c8660() __asm__("__ZN4G9Ob7f4c8660Ev");
};
struct __attribute__((aligned(8))) G11Ck {
    char pad[0x68];
    char lom_gap_0[60]; int cur;
    int chk_51c100(G11Obj *o);
};
int G11Ck::chk_51c100(G11Obj *o)
{
    int j = o->f4c8660();
    int i = cur;
    if (j != i) {
        G11Tb *t = (i >= 0 && i < 16) ? &player_table[i] : 0;
        G11Se *s = (j >= 0 && j < 16) ? &t->arr[j] : 0;
        if (s && (s->f & 0x40))
            return 0;
    }
    return 1;
}
