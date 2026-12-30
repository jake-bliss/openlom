#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap231.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
struct SpT4f1e60 {
    void *f4efe80(int id) __asm__("__ZN1T12cls4_get_recEi");
};
struct Rt4f1e60 {
    void combat_spells_used_add(int a, int b) __asm__("__ZN5G7Tab22combat_spells_used_addEii");
};
struct Ar4f1e60 : Entity {
    void f41efa0(int a) __asm__("__ZN5Ent4114army_set_stateEi");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    void f506140() __asm__("__ZN5G11Ai26army_flag29_resolve_506140Ev");
};
extern char spell_table[];
extern Rt4f1e60 g_5ccffc;
extern int combat_attacker_player;
extern int combat_defender_player;
extern int g_5577c8;
extern int g_584ca0;
extern int start_magic_proc;
extern int g_5a7d78;
extern GameScript *game_script_vm;
struct C4f1e60 {
    void f4f1df0() __asm__("__ZN4G10Q20combat_lookup_4f1df0Ev");
    int army_helper_4f1e60();
};
int C4f1e60::army_helper_4f1e60()
{
    void *o = ((SpT4f1e60 *)spell_table)->f4efe80(EF(int, 0));
    f4f1df0();
    Ar4f1e60 *s = (Ar4f1e60 *)g_state.lookup_army(EF(int, 72), 0x2f);
    if (s == 0 || o == 0)
        return 0;
    int k = EF(int, 80);
    if (k < 0)
        k = 0;
    PF(s, unsigned, LOM_USLOTF(k, 0xe8)) |= 8;
    PF(s, int, LOM_USLOTF(k, 0x10c)) = ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/4f1e60_army_helper_4f1e60.cpp:48: st: integer of unknown width: some slots here are pointers" ) ; } } ) , -1) ;
    PF(s, int, 188) = ( lom_cld ( 8 , & PF(o, int, 56 ) ));
    s->f41efa0(PF(o, int, 72));
    if (s->f420580()) {
        int own = s->owner;
        if (own == combat_attacker_player)
            g_5ccffc.combat_spells_used_add(0, EF(int, 0));
        else if (own == combat_defender_player)
            g_5ccffc.combat_spells_used_add(1, EF(int, 0));
        s->f506140();
        Entity *t = g_state.lookup_army(EF(int, 24), 0x2f);
        if (t != 0 && t->owner != s->owner) {
            PF(s, unsigned char, 232) |= 1;
            PF(t, unsigned char, 232) |= 4;
        }
        if (g_5577c8 == s->owner) {
            GameScript *vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, s->id);
            vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, EF(int, 0));
            game_script_vm->exec_checked(start_magic_proc, LOM_GPAY(g_5a7d78), -2);
        }
    }
    int own2 = s->owner;
    if (own2 == g_5a7d90[local_player_record_index].f0 && (s->flags & 0x20) && g_584ca0 == 0) {
        g_res.ui_state(1);
        g_res.ui_state(0);
    }
    return 1;
}
