#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5aa1b8;
struct Prog {
#ifdef __LP64__
    char d[0x20];
#else
    char d[0x14];
#endif
    Prog() __asm__("__ZN6G5ProgC1Ev");
    ~Prog() __asm__("__lom_thisret___ZN7G5Prog217prog_close_4875f0Ev");
    void set_total(int n) __asm__("__ZN7G5Prog318progress_bar_beginEi");
    void step(int k) __asm__("__ZN7G5Prog417progress_bar_stepEi");
};
struct Pool76 : EntityTable {
    void pool_tu_4f76b0();
};
void Pool76::pool_tu_4f76b0()
{
    if (slots == 0)
        return;
    int cnt = 0;
    for (int i = 0; i <= max_used; i++)
        if (slots[i] != 0)
            cnt++;
    if (cnt == 0)
        return;
    g_5aa1b8 = 10;
    Prog pr;
    pr.set_total(cnt);
    int k = 0;
    for (int j = 0; j <= max_used; j++) {
        Entity *o = slots[j];
        if (o) {
            k++;
            pr.step(k);
            o->vslot11();
            o->on_place();
        }
    }
}
