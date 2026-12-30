#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct __attribute__((aligned(8))) Rec {
    char p00[8];
    char lom_gap_0[8]; unsigned tag;
    char lom_gap_1[4]; int payload;
};
struct __attribute__((aligned(8))) Pl {
    char b[0x1d84];
    void f4bfd40(int *p) __asm__("__ZN1T12tsprite_add5EPi");
char lom_gap_0[828]; };
struct Obj {
    void f41b6d0() __asm__("__ZN8B10bArmy14army_tu_41b6d0Ev");
};
struct Bv {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual int owner();
    virtual int stats(int *out);
    char p04[0x24];
    char lom_gap_0[36]; int v28;
    char lom_gap_1[4]; char p2c[0x48 - 0x2c];
    char lom_gap_2[28]; Obj *o48;
    char p4c[0x58 - 0x4c];
    char lom_gap_3[12]; int v58;
    char lom_gap_4[4]; char p5c[0x84 - 0x5c];
    char lom_gap_5[40]; int v84;
    char lom_gap_6[4]; int v88;
    Rec *f43be20() __asm__("__ZN4Self17building_get_infoEv");
    void f446e90() __asm__("__ZN4Self17bldg_get44_446e90Ev");
    void go();
};
extern GameScript *game_script_vm;
extern Pl player_table[];
extern char g_msg_5565e0[];
extern unsigned g_579070;
extern int g_579074;
void Bv::go()
{
    Rec *r;
    int idx;
    Pl *pl;
    int st[5];
    struct { int v; int pval; } t;
    unsigned ptag;
    g_state.special_bldg = (Entity *)this;
    r = f43be20();
    if (r == 0)
        OutputDebugStringA(g_msg_5565e0);
    else {
        game_script_vm->exec_value(r->tag, LOM_SVSTORED(r->payload));
        f446e90();
    }
    idx = owner();
    if (idx < 0 || idx >= 16)
        pl = 0;
    else
        pl = &player_table[idx];
    if (pl != 0) {
        if (stats(st) != 0)
            pl->f4bfd40(st);
    }
    if (o48 != 0) {
        o48->f41b6d0();
        if (v58 == 14 && v84 >= 0 && (char)g_579070 != 0) {
            LOM_PUSH_FIELDS(game_script_vm, (1), v28);
            game_script_vm->exec_value(g_579070, LOM_GPAY(g_579074));
            GameScript *vm = game_script_vm;
            LOM_POP_RAW(vm, ptag, t.pval);
            switch (ptag & 0xff) {
            case 1:
                t.v = t.pval;
                break;
            case 2:
                t.v = t.pval >> 8;
                break;
            case 4:
                t.v = (int)*(float *)&t.pval;
                break;
            default:
                vm->throw_error(14);
            }
            v88 += t.v;
        }
    }
}
