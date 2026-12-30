#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct V4fbff0 {
    ~V4fbff0(); virtual void scalar_dtor_slot(unsigned);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual int s14();
    virtual int s15();
    char p[0x1c - 4];
    char lom_gap_0[24]; int location;
    Map *get_map() __asm__("__ZN4G9Ct7map_getEv");
};
struct T4fbff0 {
    char p[8];
    char lom_gap_0[8]; V4fbff0 **slots;
    char q[0x18 - 0xc];
    char lom_gap_1[12]; int max_used;
    char lom_gap_2[4]; char r[0x24 - 0x1c];
    char lom_gap_3[8]; int first;
    void entity_table_reveal_sight(int a);
};
void T4fbff0::entity_table_reveal_sight(int a)
{
    if (slots != 0 && a <= 7) {
        for (int i = first; i <= max_used; i++) {
            V4fbff0 *e = slots[i];
            if (e != 0) {
                int n = e->s14();
                if (n > 0) {
                    int l = e->s15();
                    if (l == a || (a < 0 && l >= 0 && l <= 7))
                        e->get_map()->core_helper_4a9220(e->location, n, 0, l);
                }
            }
        }
    }
}
