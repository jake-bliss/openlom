#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
struct E1VmQ : GameScript {
    void f40adb0(ScriptValue *out) __asm__("__lom_abi_bc09d13cdd");
};
struct E1Ob {
    int art_type_current_value() __asm__("__ZN8G1CRec8022art_type_current_valueEv");
    int f451970() __asm__("__ZN4Self14city_tu_451970Ev");
    int f440e90() __asm__("__ZN4Self21building_barter_valueEv");
    int f50fe80() __asm__("__ZN4Self24tsprite_get_barter_valueEv");
    int f421960() __asm__("__ZN4Self16army_total_valueEv");
};
struct __attribute__((aligned(8))) E1Sl {
    char p[0x4c];
    int f5221f0(int a, int b) __asm__("__lom_abi_af2c2996b6");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) E1En : E1Ob {
    char p0[0xc4];
    char lom_gap_0[188]; E1Sl sl[1];
};
struct E1Nd {
    int first;
};
struct E1Cs {
    E1En *f482ac0(int a, int b) __asm__("__ZN9GameState4findEii");
    E1Nd *f4298a0(int id, int *o1, int *o2) __asm__("__ZN7G1DTab219world_find_artifactEiPiS0_");
};
struct __attribute__((aligned(8))) E1Rr {
    char p0[0x8c];
    char lom_gap_0[108]; unsigned tg;
    char lom_gap_1[4]; int pl;
};
struct E1Nn {
    E1Rr *f4efe80(int i) __asm__("__ZN1T12cls4_get_recEi");
};
struct E1It {
    short id;
    char p2;
    char p3;
    char kind;
    char sub;
    int item_dispatch();
    void barter_item_revalidate_unit() __asm__("__ZN8G2aBItem27barter_item_revalidate_unitEv");
};
extern E1VmQ *game_script_vm;
extern E1Cs g_5aa12c;
extern E1Nn spell_table;
extern int g_578a68, g_578a6c;
extern int g_5789c8, g_5789cc;
extern int g_5789c0, g_5789c4;
extern int g_5789d8, g_5789dc;
lom_iptr __cdecl f427b80(int a) __asm__("__Z12art_type_defi");
#define E1PUSH(val) \
    do { \
        ScriptValue sv_; \
        sv_.tag = 1; \
        sv_.i = (val); \
        E1VmQ *v_ = game_script_vm; \
        if (v_->sp != zz) { \
            ScriptValue *s_ = v_->stack; \
            int n_ = v_->sp - 1; \
            v_->sp = n_; \
            s_[n_] = sv_; \
        } else { \
            v_->raise_error(3); \
        } \
    } while (0)
int E1It::item_dispatch()
{
    E1VmQ *vm;
    int zz = 0;
    struct Fr {
        int res;
        int w[2];
        int o2; int  o1;
        ScriptValue tmp;
    } f;
    f.res = zz;
    int ok;
    switch (kind) {
    case 1:
        E1PUSH((int)id);
        game_script_vm->exec_value(g_578a68, LOM_GPAY(g_578a6c));
        vm = game_script_vm;
        vm->f40adb0(&f.tmp);
        ok = script_value_decode(&f.tmp, &f.res, &f.w[1], (float *)&f.w[0]);
        break;
    case 2:
        E1PUSH((int)id);
        game_script_vm->exec_value(g_5789c8, LOM_GPAY(g_5789cc));
        vm = game_script_vm;
        vm->f40adb0(&f.tmp);
        ok = script_value_decode(&f.tmp, &f.res, &f.w[0], (float *)&f.w[1]);
        break;
    case 3:
        E1PUSH((int)id);
        game_script_vm->exec_value(g_5789c0, LOM_GPAY(g_5789c4));
        vm = game_script_vm;
        vm->f40adb0(&f.tmp);
        ok = script_value_decode(&f.tmp, &f.res, &f.w[0], (float *)&f.w[1]);
        break;
    case 4:
        game_script_vm->push(1, LOM_SVN(id));
        game_script_vm->exec_value(g_5789d8, LOM_GPAY(g_5789dc));
        vm = game_script_vm;
        vm->f40adb0(&f.tmp);
        ok = script_value_decode(&f.tmp, &f.res, &f.w[0], (float *)&f.w[1]);
        break;
    case 5: {
        barter_item_revalidate_unit();
        E1En *e = g_5aa12c.f482ac0(id, zz);
        if (e == (E1En *)zz)
            return 0;
        int ix = sub;
        return e->sl[ix].f5221f0(id, ix);
    }
    case 6: {
        E1Rr *r = spell_table.f4efe80(id);
        game_script_vm->exec_value(r->tg, LOM_SVSTORED(r->pl));
        vm = game_script_vm;
        vm->f40adb0(&f.tmp);
        ok = script_value_decode(&f.tmp, &f.res, &f.w[0], (float *)&f.w[1]);
        break;
    }
    case 7: {
        lom_iptr o = 0;
        E1Nd *n = g_5aa12c.f4298a0(id, &f.o1, &f.o2);
        if (n != 0)
            o = f427b80(n->first);
        if (o == 0)
            return 0;
        return ((E1Ob *)o)->art_type_current_value();
    }
    case 8:
        return g_5aa12c.f482ac0(id, 3)->f451970();
    case 9:
        return g_5aa12c.f482ac0(id, 2)->f440e90();
    case 10:
        barter_item_revalidate_unit();
        return g_5aa12c.f482ac0(id, zz)->f421960();
    case 11:
        return g_5aa12c.f482ac0(id, 1)->f50fe80();
    default:
        return 0;
    }
    if (ok == 0) {
        vm->throw_error(0xe);
        return 0;
    }
    return f.res;
}
