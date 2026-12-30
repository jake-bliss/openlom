#include "../../include/lom/unit.h"
struct V47e930 {
    ~V47e930(); virtual void scalar_dtor_slot(unsigned);
    char p[0x38];
    char lom_gap_0[56]; V47e930 *next;
};
extern V47e930 *follower_free_list_head;
extern unsigned char g_583400;
void __cdecl follower_pool_destroy()
{
    if (g_583400 & 1)
        return;
    g_583400 |= 1;
    while (follower_free_list_head != 0) {
        V47e930 *p = follower_free_list_head;
        follower_free_list_head = follower_free_list_head->next;
        lom_delete(p);
    }
    follower_free_list_head = 0;
}
