#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#endif
struct Msg {
    int id, f4;
};
struct Rec {
    int own;
    char pad[0x3fc];
    int a() __asm__("__ZN5G12Z57f52d160Ev");
};
struct G {
    void a(int, int, int);
};
#ifndef __LP64__
ArmyUnit *__stdcall find482ac0(int, int);
#endif
extern int local_player_record_index;
extern int new_location_proc, g_5a7be8;
#ifdef __LP64__
extern GameScript *game_script_vm;
#else
extern G *game_script_vm;
#endif
int __stdcall army_tu_41e0d0(Msg *m)
{
#ifdef __LP64__
    ArmyUnit *e = g_state.find_unit(m->id, 0);
#else
    ArmyUnit *e = find482ac0(m->id, 0);
#endif
    if (!e)
        return 0;
    int f = 0;
    if (e->f420560() && (e->flags & 0x20))
        if (e->owner == PF(g_5a7d90, int, local_player_record_index << 10))
            if (e->id == ((Rec *)g_5a7d90)[local_player_record_index].a())
                f = 1;
    e->f41e170(m->f4);
    if (f)
#ifdef __LP64__
        game_script_vm->exec_checked(new_location_proc, LOM_GPAY(g_5a7be8), 0);
#else
        game_script_vm->a(new_location_proc, g_5a7be8, 0);
#endif
    return 1;
}
