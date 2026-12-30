#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ent::army_set_held_prisoner(char *p)
{
    if (p != 0) {
        G2C(int, 2376) = lom_cld ( 8 , & ( *(int *)(p + ( 80 ) ) ));
        return;
    }
    G2C(int, 2376) = -1;
}
