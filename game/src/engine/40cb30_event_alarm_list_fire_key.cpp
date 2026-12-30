extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct Node3c {
    int d[13];
    char lom_gap_0[52]; int key;
    Node3c *next;
    Node3c() __asm__("__lom_thisret___ZN4G1BT21time_node_ctor_40c580Ev");
    ~Node3c() __asm__("__lom_thisret___Z21time_node_dtor_40c5a0v");
    void release(lom_iptr a) __asm__("__ZN5ArmyH21event_alarm_node_fireEP1Q");
};
struct List3c {
    Node3c *head;
    int f4; char lom_gap_0[4]; int  f8;
    int busy;
    void free_node(Node3c *n) __asm__("__ZN8G1BListC24event_alarm_node_recycleEP8G1BNodeC");
    void event_alarm_list_fire_key(lom_iptr arg, int key);
};
void List3c::event_alarm_list_fire_key(lom_iptr arg, int key)
{
    Node3c *prev = 0;
    Node3c tmp;
    busy = 1;
    for (Node3c *p = head; p; p = p->next) {
        if (p->key == key) {
            tmp = *p;
            if (!prev)
                head = p->next;
            else
                prev->next = p->next;
            free_node(p);
            tmp.release(arg);
            break;
        }
        prev = p;
    }
    busy = 0;
}
