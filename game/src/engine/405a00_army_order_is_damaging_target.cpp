#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct __attribute__((aligned(8))) G1AF0 { char p[0x10]; char lom_gap_0[16]; char fl; int army_order_is_damaging_target(); };
int G1AF0::army_order_is_damaging_target() { int t = fl; return (unsigned)(t & 2) >> 1; }
