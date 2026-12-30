#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Msg {
    int id, f4, f8, fc, f10;
};
extern char *game_script_vm;
#ifndef __LP64__
Entity *__stdcall find482ac0(int, int);
#endif
void __cdecl h41de50(Entity *, int, int, char *) __asm__("__Z20script_set_unit_dataP6EntityiiPc");
int __stdcall army_tu_41cad0(Msg *m)
{
#ifdef __LP64__
    Entity *e = g_state.find(m->id, 0);
#else
    Entity *e = find482ac0(m->id, 0);
#endif
    if (!e)
        return 0;
    int x = m->fc, y = m->f10;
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
    h41de50(e, m->f4, m->f8, game_script_vm);
    return 1;
}
