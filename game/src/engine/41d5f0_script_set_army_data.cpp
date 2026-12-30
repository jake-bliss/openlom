#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
extern char g_555a1c[];
extern char g_555a3c[];
extern char g_555a68[];
extern char g_555a94[];
extern char g_555ac0[];
extern char g_555ae8[];
extern char g_555b14[];
extern char g_555b40[];
struct Val {
    char t;
    char p[3];
    int v;
};
struct VM {
    void f40adb0(Val *) __asm__("__lom_abi_bc09d13cdd");
};
struct Eh : Entity {
    void f41da40(int);
};
#ifdef __LP64__
extern "C" void lom_army_set_name(void *army, char *name);
#endif
extern int map_loc_count;
extern Map g_5ae958;
int __cdecl f4026a0(Val *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define S(a) ((char *)(a))
#define FAIL(vm) \
    do { \
        ((GameScript *)(vm))->script_report_current_error(); \
        PF(vm, int, 0x90) = 0; \
        PF(vm, int, 0xa4) = 0; \
    } while (0)
void __cdecl script_set_army_data(Entity *e, int sel, char *vm)
{
    Val u;
    int v, b, c;
    if (e == 0) {
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555b40)));
        if (PF(vm, int, 168) < PF(vm, int, 172)) {
            PF(vm, int, 168)++;
            return;
        }
        PF(vm, int, 248) = 6;
        goto fail;
    }
    switch (sel) {
    case 0:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c))
            goto failE;
        if (v >= 1 && v <= 15) {
            lom_cst(8, &(PF(e, int, 152)),  (v));
            return;
        }
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555b14)));
        return;
    case 1:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c))
            goto failE;
        if (v < 0 || v >= map_loc_count) {
            ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555ae8)));
            return;
        }
        g_5ae958.move_entity(e, e->location, v);
        e->on_place();
        return;
    case 2:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c))
            goto failE;
        if ((v < 0 || v >= 16) && v != -1) {
            ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555ac0)));
            return;
        }
        g_state.army_set_owner(e, v);
        return;
    case 7:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c))
            goto failE;
        if (v >= 1 && v <= 15) {
            lom_cst(8, &(PF(e, int, 160)),  (v));
            return;
        }
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555a94)));
        return;
    case 8:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c))
            goto failE;
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555a68)));
        return;
    case 9:
#ifdef __LP64__
    {
        unsigned long q[2];
        ((VM *)vm)->f40adb0((Val *)q);
        if (((GameScript *)vm)->army_reset_41da00())
            return;
        if ((q[0] & 0xff) != 8)
            ((GameScript *)vm)->raise_error(0xe);
        else if (q[1])
            lom_army_set_name(e, (char *)q[1]);
        return;
    }
#else
        LOM_SVPOP8((VM *)vm, &u);
        if (((GameScript *)vm)->army_reset_41da00()) {
            v = 0;
        } else if (u.t != 8) {
            ((GameScript *)vm)->raise_error(0xe);
            v = 0;
        } else {
            v = u.v;
        }
        if (v)
            ((Eh *)e)->f41da40(v);
        return;
#endif
    case 10:
    case 11:
    case 12:
    case 13:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c)) {
            ((GameScript *)vm)->raise_error(0xe);
            return;
        }
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555a3c)));
        return;
    case 14:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c)) {
            ((GameScript *)vm)->raise_error(0xe);
            return;
        }
        lom_cst(8, &(PF(e, int, 96)),  (v));
        return;
    case 15:
        LOM_SVPOP8((VM *)vm, &u);
        if (!f4026a0((Val *)LOM_SVWIDE(u), &v, &b, &c)) {
            ((GameScript *)vm)->raise_error(0xe);
            return;
        }
        ((ArmyUnit *)e)->army_set_facing(v & 7);
        return;
    default:
        ((GameScript *)vm)->script_raise_error_message(S(LOM_P2I(&g_555a1c)));
        LOM_SVPOP8((VM *)vm, &u);
        return;
    }
failE:
    PF(vm, int, 248) = 0xe;
fail:
    do { ((GameScript *)(vm))->script_report_current_error(); PF(vm, int, 248) = 0; PF(vm, int, 288) = 0; } while (0);
}
