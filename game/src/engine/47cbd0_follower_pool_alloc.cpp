#include "../../include/lom/unit.h"
struct P47cbd0 {
    void ctor() __asm__("__ZN5G10Rt16obj_reset_4f5960Ev");
    void init() __asm__("__ZN4Cls79cls7_initEv");
};
struct Pool47 {
    P47cbd0 *get() __asm__("__ZN5Pool718follower_pool_takeEv");
};
extern Pool47 follower_free_list_head;
P47cbd0 *__cdecl follower_pool_alloc()
{
    P47cbd0 *p = follower_free_list_head.get();
    if (p != 0) {
        p->ctor();
        p->init();
    }
    return p;
}
