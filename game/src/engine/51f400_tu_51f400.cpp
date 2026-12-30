#include "../../include/lom/unit.h"
extern int ai_event_type, event_army, game_script_vm;
struct O51f400 {
    void m(long, int) __asm__("__ZN6List3c25event_alarm_list_fire_keyEli");
};
extern O51f400 g_5aeea0;
struct __attribute__((aligned(8))) P51f400 {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[0x550 - 0x2c];
    char lom_gap_2[808]; int f550;
};
void __stdcall tu_51f400(P51f400 *p)
{
    int t = p->f28;
    ai_event_type = 0x13;
    event_army = t;
    int u = p->f550;
    long g = *(long *)&game_script_vm;
    g_5aeea0.m(g, u);
}
