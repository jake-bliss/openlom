#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern GameScript *game_script_vm;
extern int generic_event_proc, g_5a7d88;
extern int *g_5ae970;
extern int g_5553e8[8];
struct __attribute__((aligned(8))) Obj {
    char p[LOM_SZ(0x20, 0x40)];
    int v20;
};
#ifdef __LP64__
static_assert(__builtin_offsetof(Obj, v20) == 0x40, "G1DSp word 8");
#endif
struct Reg {
    Obj *aura_type_table_get(int) __asm__("__ZN6G1DReg19aura_type_table_getEi");
};
extern Reg g_5cd334;
struct Q {
    int f42d540() __asm__("__ZN2C918cls9_helper_42d540Ev");
    void f41dbd0(int, int, int) __asm__("__ZN4Self14army_tu_41dbd0Eiii");
    void f41dc10(int) __asm__("__ZN4Self14army_tu_41dc10Ei");
    void imp_player_set_heading(int) __asm__("__ZN4G6Sw22imp_player_set_headingEi");
};
int __cdecl f4026a0(ScriptValue *, int *, int *, float *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
static inline int ok(int x)
{
    return x >= 1 && x <= 5;
}
void __stdcall cls9_helper_40a9d0(Entity *a, Entity *b)
{
    if (!(~b->flags & 0x100))
        return;
    Entity *e = a;
    int la = e->location;
    int lb = b->location;
    int adj = 0;
    for (int i = 0; i < 8; i++)
        if (g_5ae970[la * 8 + i] == lb)
            adj = 1;
    if (!adj)
        return;
    int dir = g_state.map.direction(la, lb);
    int kind;
    if (ok(PF(e, int, 136))) {
        if (ok(PF(b, int, 136)))
            kind = 3;
        else
            kind = 0;
    } else if (ok(PF(b, int, 136)))
        kind = 1;
    else
        kind = 2;
    GameScript *vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, e->id);
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, 0);
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, kind + 4);
    game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
    vm = game_script_vm;
    ScriptValue v;
    LOM_POP_VALUE_RAISE(vm, v);
    int fx;
    float fl;
    if (f4026a0(&v, (int *)&a, &fx, &fl) == 0)
        vm->raise_error(0xe);
    Obj *o = g_5cd334.aura_type_table_get((int)a);
    if (o == 0)
        return;
    if (((Q *)&PF(e, char, 2248))->f42d540() != 0) {
        int cur = PF(e, int, 2264);
        for (int *p = g_5553e8; p < g_5553e8 + 8; p++)
            if (cur == *p)
                return;
    }
    g_5553e8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5592040 + lom_ix(kind) * 4) - 5593920) / 4)] = (int)a;
    ((Q *)e)->f41dbd0((int)a, 0, o->v20);
    ((Q *)e)->f41dc10(1);
    if (PF(e, Q *, 2280))
        PF(e, Q *, 2280)->imp_player_set_heading(dir);
    if (PF(e, Q *, 2288))
        PF(e, Q *, 2288)->imp_player_set_heading(dir);
    if (PF(e, Q *, 2296))
        PF(e, Q *, 2296)->imp_player_set_heading(dir);
    if (PF(e, Q *, 2304))
        PF(e, Q *, 2304)->imp_player_set_heading(dir);
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, e->id);
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, b->id);
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, 8);
    game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
    vm = game_script_vm;
    v = vm->pop();
    int id2;
    if (f4026a0(&v, &id2, &fx, (float *)&b) == 0)
        vm->raise_error(0xe);
}
