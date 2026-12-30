#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern char g_5cd358[];
extern int net_tick;
extern int g_584aa4;
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
struct G5UnS : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern G5UnS *game_script_vm;
struct G5XferG { void f4b4a50() __asm__("__Z17net_checksum_initPi"); };
struct G5ResT { void f5000f0(int a) __asm__("__ZN4D5Sc19scene_switch_5000f0Ei"); char *f505110(int a, int b) __asm__("__ZN4E4Fn19save_temp_file_pathEii"); };
void f48cdb0(void) __asm__("__Z15net_frame_resetv");
void __cdecl f53a790(char *p);
struct G5GsU : GameState { void net_begin_turn_4843d0(); void f484220() __asm__("__ZN5G5GsR24send_game_started_packetEv"); };
void G5GsU::net_begin_turn_4843d0()
{
    net_tick = 0;
    if (network_session != 0)
        *(int *)((char *)network_session + (232)) = 1;
    ((G5XferG *)&g_5cd358)->f4b4a50();
    G5UnS *u = game_script_vm;
    int v = *(int *)((char *)this + (32048));
    lom_dbg_tn("gsturn", v, 0, 0, 0);
#ifdef __LP64__
    if (u->sp != 0) {
        VM_PUSH_LOCALVAL((VmQ *)u, 1, v);
    } else {
#else
    if (u->sp != 0) {
        int k = u->sp - 1;
        u->sp = k;
        int base = u->f50;
        *(int *)(base + k * 8) = 1;
        *(int *)(base + 4 + k * 8) = v;
    } else {
#endif
        u->error_code = 3;
        u->f4d4550();
        u->error_code = 0;
        u->error_aux = 0;
    }
    game_script_vm->f4d05e0(*(unsigned *)((char *)this + (32052)), *(int **)((char *)this + (32056)));
    ((G5ResT *)&g_res)->f5000f0(2);
    f484220();
    f48cdb0();
    g_584aa4 = 0;
    char *c = ((G5ResT *)&g_res)->f505110(5, -1);
    f53a790(c);
}
#else
extern char g_5cd358[];
extern int net_tick;
extern int g_584aa4;
struct G5UnS {
    char p0[0x50];
    int f50;
    int f54;
    char p58[0x38];
    int f90;
    char p94[0x10];
    int fa4;
    void f4d4550();
    void f4d05e0(unsigned a, int *b);
};
extern G5UnS *game_script_vm;
struct G5XferG { void f4b4a50(); };
struct G5ResT { void f5000f0(int a); char *f505110(int a, int b); };
void f48cdb0(void);
void __cdecl f53a790(char *p);
struct G5GsU : GameState { void net_begin_turn_4843d0(); void f484220(); };
void G5GsU::net_begin_turn_4843d0()
{
    net_tick = 0;
    if (network_session != 0)
        *(int *)((char *)network_session + 0xd8) = 1;
    ((G5XferG *)&g_5cd358)->f4b4a50();
    G5UnS *u = game_script_vm;
    int v = *(int *)((char *)this + 0x4fb4);
    if (u->f54 != 0) {
        int k = u->f54 - 1;
        u->f54 = k;
        int base = u->f50;
        *(int *)(base + k * 8) = 1;
        *(int *)(base + 4 + k * 8) = v;
    } else {
        u->f90 = 3;
        u->f4d4550();
        u->f90 = 0;
        u->fa4 = 0;
    }
    game_script_vm->f4d05e0(*(unsigned *)((char *)this + 0x4fb8), *(int **)((char *)this + 0x4fbc));
    ((G5ResT *)&g_res)->f5000f0(2);
    f484220();
    f48cdb0();
    g_584aa4 = 0;
    char *c = ((G5ResT *)&g_res)->f505110(5, -1);
    f53a790(c);
}
#endif
