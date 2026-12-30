#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5834f8;
struct __attribute__((aligned(8))) G3HEn {
    char p[0x34];
    char lom_gap_0[52]; unsigned char f34;
};
struct G3HEL {
    G3HEn *f4fbe60(G3HEn *cur, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
struct G3HUS {
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct G3HPl {
    char p0[0x658];
    char lom_gap_0[936]; int a658;
    int a65c;
    char p660[0x4848 - 0x660];
    char lom_gap_1[10216]; G3HEL list;
    char p4849[0x5024 - 0x4849];
    char lom_gap_2[508]; int f5024;
    char p5028[4];
    unsigned f502c;
    int *f5030;
    int player_mask_update_460eb0(int v);
};
int G3HPl::player_mask_update_460eb0(int v)
{
    char *s1;
    char *s2;
    int i = a658;
    if (i < 0 || i >= 0x10)
        s1 = 0;
    else
        s1 = (char *)this + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256);
    i = a65c;
    if (i < 0 || i >= 0x10)
        s2 = 0;
    else
        s2 = (char *)this + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256);
    int b = 0;
    if (s1 != 0 && s2 != 0) {
        if ((s1[(5920)] & 2) == 0 || (s2[(5920)] & 2) == 0)
            b = 0;
        else
            b = 1;
    }
    if (!(b | g_5834f8)) {
        if (v < 0)
            v = 0;
        if (f5024 != v && (f5024 = v, v == 0)) {
            for (G3HEn *e = list.f4fbe60(0, 0); e != 0; e = list.f4fbe60(e, 0))
                e->f34 |= 2;
        }
        ((G3HUS *)g_vm_5a7b78)->f4d05e0(f502c, f5030);
    }
    return 1;
}
