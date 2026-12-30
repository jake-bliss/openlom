#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ent::army_make_prisoner_of(char *p)
{
    if (p != 0) {
        lom_cst(8, &((*(int *)((char *)this + (2368)))),  (lom_cld(8, &(*(int *)(p + (80))))));
        G2C(int, 2380) = ( lom_cld ( 8 , & G2C(int, 144 ) ));
        lom_cst(8, &((*(int *)((char *)this + (144)))),  (lom_cld(8, &(*(int *)(p + (144))))));
        G2C(int, 2388) = 0;
        G2C(int, 2392) = 0;
        G2C(char, 2396) = 0;
        G2C(int, 2384) = 0;
        lom_cst(8, &((*(unsigned *)((char *)this + (96)))),  ((*(unsigned *)((char *)this + (96))) & 0x9fffffff));
        f415b10(p, 0);
        return;
    }
    army_restore_from_prisoner();
}
