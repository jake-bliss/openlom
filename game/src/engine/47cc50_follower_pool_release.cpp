#include "../../include/lom/unit.h"
struct T47cc50 {
    char p[0x3c];
    char lom_gap_0[60]; T47cc50 *next;
    void clear() __asm__("__ZN7T47cb0014cls7_tu_47cb00Ev");
};
extern T47cc50 *follower_free_list_head;
void __cdecl follower_pool_release(T47cc50 *e)
{
    e->clear();
    e->next = follower_free_list_head;
    follower_free_list_head = e;
}
