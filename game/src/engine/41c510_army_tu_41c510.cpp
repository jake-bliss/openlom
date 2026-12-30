#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Msg {
    int id, f4, f8, fc;
};
extern char *game_script_vm;
#ifndef __LP64__
Entity *__stdcall find482ac0(int, int);
#endif
void __cdecl h41d5f0(Entity *, int, char *) __asm__("__Z20script_set_army_dataP6EntityiPc");
int __stdcall army_tu_41c510(Msg *m)
{
#ifdef __LP64__
    Entity *e = g_state.find(m->id, 0);
#else
    Entity *e = find482ac0(m->id, 0);
#endif
    if (!e)
        return 0;
    int x = m->f8, y = m->fc;
    char *gs = game_script_vm;
    if (((GameScript *)gs)->sp) {
        int n = --((GameScript *)gs)->sp;
        int *st = ((int *)((GameScript *)gs)->stack);
        lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (x));
        lom_cst(8, &(st[(((lom_ix(n * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (y));
    } else {
        ((GameScript *)gs)->error_code = 3;
        ((GameScript *)gs)->report();
        ((GameScript *)gs)->error_code = 0;
        ((GameScript *)gs)->error_aux = 0;
    }
    h41d5f0(e, m->f4, game_script_vm);
    return 1;
}
