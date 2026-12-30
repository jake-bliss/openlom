extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct G1APathQ {
    void f407480(const void *src, int n) __asm__("__ZN7G1APath20army_path_set_pointsEPKvi");
    int f407500(int *out) __asm__("__ZN8G1APath723army_path_current_pointEPi");
};
struct __attribute__((aligned(8))) G1AOrd {
    int cmd;
    char lom_gap_0[4]; int a;
    char lom_gap_1[4]; int b;
    char lom_gap_2[4]; int c;
    char lom_gap_3[4]; unsigned char bits;
    char p11[3];
    char lom_gap_4[4]; int d;
    char lom_gap_5[4]; char p18[4];
    G1ABody body;
    int army_load_order_from_command(int *m);
};
int G1AOrd::army_load_order_from_command(int *m)
{
    int loc[2];
    lom_cst(8, &(cmd),  (m[1]));
    lom_cst(8, &(a),  (m[2]));
    lom_cst(8, &(b),  (m[3]));
    lom_cst(8, &(c),  (m[2]));
    lom_cst ( 8 , & ( d ) , ( PF(m, unsigned char, 0x10)) ) ;
    bits = bits & 0xfc;
    switch (cmd) {
    case 0xe:
        ((G1APathQ *)&body)->f407480(&PF(m, int, 0x15), PF(m, char, 0x12));
        ((G1APathQ *)&body)->f407500(loc);
        lom_cst(8, &(b),  (g_state.map.loc_index(loc[0], loc[1])));
        return 1;
    case 0xf:
        ((G1APathQ *)&body)->f407480(&PF(m, int, 0x15), PF(m, char, 0x12));
        return 1;
    case 3:
        lom_cst(8, &(b),  (-1));
        return 1;
    case 6:
        PF(this, char, 33) = 0;
        return 1;
    case 4:
    case 0x16:
        body = PF(m, G1ABody, 0x11);
        break;
    }
    return 1;
}
