#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BNode {
    char p00[0x44];
    char lom_gap_0[12]; G1BNode *f44;
    void f40b0d0() __asm__("__Z21time_pop_frame_40b0d0v");
};
struct G1BT {
    G1BNode *f0;
    G1BNode *f4;
    void tick_alarm_list_free();
};
void G1BT::tick_alarm_list_free()
{
    G1BNode *n = f0;
    while (n != 0) {
        G1BNode *p = n;
        n = p->f44;
        if (p != 0) {
            p->f40b0d0();
            eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
        }
    }
    n = f4;
    while (n != 0) {
        G1BNode *p = n;
        n = p->f44;
        if (p != 0) {
            p->f40b0d0();
            eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
        }
    }
}
