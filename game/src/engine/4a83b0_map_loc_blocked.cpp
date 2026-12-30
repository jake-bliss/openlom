#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char map_move_cs[];
extern void(__stdcall *g_54d0d8)(void *);
extern void(__stdcall *g_54d0dc)(void *);
#include "../../include/lom/direct.h"
struct __attribute__((aligned(8))) Td4a83b0 {
    char p[0x10];
    char lom_gap_0[16]; unsigned f10;
};
struct Tl4a83b0 {
    Td4a83b0 *m(int) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern Tl4a83b0 g_5cd304;
struct M4a83b0 : Map {
    int map_loc_blocked(int loc);
};
int M4a83b0::map_loc_blocked(int loc)
{
    int found = 0;
    if (locs != 0 && locs[loc].head != 0) {
        g_54d0d8(map_move_cs);
        for (Entity *e = locs[loc].head; e != 0 && !found; e = e->next) {
            switch (e->class_id) {
            case 1: {
                Td4a83b0 *d = g_5cd304.m(e->owner);
                if (d == 0 || (d->f10 & 0x1c0000) != 0)
                    found = 1;
                break;
            }
            case 7:
                break;
            default:
                found = 1;
            }
        }
        g_54d0dc(map_move_cs);
    }
    return found;
}
