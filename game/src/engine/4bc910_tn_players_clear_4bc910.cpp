#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Tn::f4bc910()
{
#ifdef __LP64__
    G8Pl *p = (G8Pl *)((GameState *)this)->players;
#else
    G8Pl *p = (G8Pl *)((char *)this + 0x5068);
#endif
    int n = 16;
    do {
        p->fx_set_init(*(int *)((char *)p + (16)), *(int *)p, -1);
        p->fx_set_set_action(3);
#ifdef __LP64__
        p = (G8Pl *)((char *)p + sizeof(Player));
#else
        p = (G8Pl *)((char *)p + 0x1d84);
#endif
        n--;
    } while (n != 0);
}
