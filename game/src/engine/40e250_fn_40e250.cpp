#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Node {
    unsigned mask;
    char lom_gap_0[4]; unsigned flags;
    char lom_gap_1[4]; int id;
    char lom_gap_2[4]; char p0c[0x40 - 0xc];
    char lom_gap_3[52]; Node *next;
    void f40dfb0() __asm__("__ZN12G1CSel40dfb09tu_40dfb0Ev");
    void f40dd00(void *p) __asm__("__ZN5ArmyH24discover_alarm_node_fireEP1Q");
};
struct Eo {
    virtual void s0();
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
    virtual int v14();
    char p04[0x18];
    char lom_gap_0[24]; int location;
    char lom_gap_1[4]; char p20[0x48 - 0x20];
    char lom_gap_2[40]; int owner;
};
struct M : Map {
};
struct Self {
    Node *head;
    char p04[8];
    char lom_gap_0[4]; int busy;
    void f40d760(Node *n) __asm__("__ZN13G1CFree40d7609tu_40d760EP13G1CNode40d760");
    void go(void *param, int id);
};
extern int g_55572c;
extern int g_578138;
extern double g_54d3a0;
void Self::go(void *param, int id)
{
    Node *prev = 0;
    Eo *ent;
    Node *cur;
    int done;
    unsigned bit;
    ent = (Eo *)g_state.find(id, 0);
    if (ent == 0 || ent->owner < 0 || ent->owner == 15)
        return;
    g_55572c = id;
    done = 0;
    bit = 1 << (ent->owner & 31);
    busy = 1;
    cur = head;
    while (cur != 0 && done == 0) {
        int rem = 0;
        Eo *t = (Eo *)g_state.map.table.get(cur->id);
        if (t != 0) {
            cur->f40dfb0();
            if ((bit & cur->mask) != 0 && ((Map *)&g_state.map)->map_loc_is_explored(t->location, ent->owner) != 0) {
                int lim = ent->v14();
                if ((int)(((Map *)&g_state.map)->euclid(t->location, ent->location) - g_54d3a0) <= lim) {
                    cur->f40dd00(param);
                    rem = g_578138 != 0;
                    cur->mask &= ~bit;
                    if (cur->mask == 0 || (cur->flags & 1) != 0)
                        rem = 1;
                    done = 1;
                }
            }
            if (cur->mask == 0)
                rem = 1;
        } else
            rem = 1;
        if (rem) {
            Node *nx = cur->next;
            if (prev == 0) {
                head = nx;
                f40d760(cur);
            } else {
                prev->next = nx;
                f40d760(cur);
            }
            cur = nx;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    busy = 0;
}
