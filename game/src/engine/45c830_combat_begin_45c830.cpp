#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g2bnet.h"
extern "C" void lom_trail(const char *);
extern unsigned custom_play_proc;
extern int g_5a7d20;
extern unsigned enter_exit_progress_filename_proc;
extern int g_5aa1c8;
extern int g_584ca0;
extern int g_5a8078[];
extern int local_player_record_index;
struct G3DImp {
    void cursor_set_type(int) __asm__("__ZN5G4CUi15cursor_set_typeEj");
    void cursor_redraw() __asm__("__ZN5G4CUi13cursor_redrawEv");
};
extern G3DImp g_5a9e04;
void __cdecl f48c3c0(int) __asm__("__Z20net_drop_from_48c3c0j");
void __cdecl f48c140() __asm__("__Z17net_frame_restorev");
void __cdecl f48c6a0() __asm__("__Z23net_collect_acks_48c6a0v");
struct G3DB {
    void path_job_queues_drain() __asm__("__ZN5G4CL221path_job_queues_drainEv");
};
struct G3DC {
    void f42e5a0(G3DVm *, int) __asm__("__ZN6G1DSn312autocalc_runEP6G1DVm3i");
};
struct __attribute__((aligned(8))) G3DBeg {
    char p[0x3b24];
    char lom_gap_0[9188]; G3DC c;
    char q[0x228bc - 0x3b24 - 1];
    char lom_gap_1[15744]; G3DB b;
    char r[0x22db0 - 0x228bc - 1];
    char lom_gap_2[396]; G2BNet a;
    int combat_begin_45c830(lom_iptr);
    void f45c9b0() __asm__("__ZN12G3MCombat9b017combat_reload_mapEv");
};
int G3DBeg::combat_begin_45c830(lom_iptr)
{
    lom_trail("battle: begin");
    if ((char)custom_play_proc != 0) {
        g3d_push1(game_script_vm, 0);
        game_script_vm->f4d09a0(custom_play_proc, LOM_GPAY(g_5a7d20), -1);
    }
    if ((char)enter_exit_progress_filename_proc != 0) {
        g3d_push1(game_script_vm, 0);
        game_script_vm->f4d05e0(enter_exit_progress_filename_proc, LOM_GPAY(g_5aa1c8));
    }
    f48c3c0(2);
    int r = 0;
    if (PF(this, int, 32124) == 0) {
        PF(this, int, 32124) = 1;
        PF(this, int, 32136) = 1;
        g_584ca0 = 0;
        g_5a9e04.cursor_set_type(0x2b);
        g_5a9e04.cursor_redraw();
        f48c140();
        f48c6a0();
        if (g_5a8078[local_player_record_index * 0x100] == 3) {
            PF(this, int, 32176) = 0;
            a.f4372e0();
            b.path_job_queues_drain();
            c.f42e5a0(game_script_vm, 0);
            f45c9b0();
        }
        r = 1;
    }
    return r;
}
