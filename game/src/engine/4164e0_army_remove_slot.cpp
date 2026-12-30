extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap231.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
struct __attribute__((aligned(8))) It {
    int d[19];
char lom_gap_0[44]; };
struct Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};
struct Slot {
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    void unit_slot_release() __asm__("__ZN5G12St17unit_slot_releaseEv");
};
struct ArmyH : ArmyA {
    int army_remove_slot(int idx, int flag);
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
int ArmyH::army_remove_slot(int idx, int flag)
{
    if (idx >= 0 && idx < this->unit_count) {
        if (flag != 0) {
            Slot *s = (Slot *)(USLOT(this, idx));
            if (s->unit_is_leader() != 0)
                flag = idx + 1;
            s->unit_slot_release();
        }
        this->unit_count--;
        It *items = (It *)((char *)this + (384));
        for (int j = idx; j < this->unit_count; j++)
            items[j] = items[j + 1];
        It *e = &items[this->unit_count];
        lom_cst(8, &(e->d[(10)]),  (0));
        lom_cst(8, &(e->d[(12)]),  (0));
        lom_cst(8, &(e->d[(8)]),  (0));
        if (flag != 0) {
            if (this->unit_count < 1) {
                if ((this->flags & 0x1c00000) != 0)
                    army_exit_site();
                f4176d0(0);
                g_state.fn_483be0(this);
                return 1;
            }
            ((Vt *)this)->v11();
            return 0;
        }
    }
    return 1;
}
