#include "../../include/lom/unit.h"
extern int container_drag_state;
struct __attribute__((aligned(8))) G3CObj28 {
    char p[0x28];
    char lom_gap_0[32]; int a[4];
    int f38;
    void container_drop_place_item(int *, int) __asm__("__ZN6J1TabD25container_drop_place_itemEP11J1Req46cf70i");
    void go(int, int);
};
void G3CObj28::go(int, int)
{
    container_drag_state = 2;
    container_drop_place_item(a, f38);
}
