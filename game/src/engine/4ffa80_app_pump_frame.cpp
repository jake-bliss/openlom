#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/direct.h"
struct D5Msg {
    int hwnd, message, wparam, lparam, time, x, y;
};
struct D5Smk {
    char p00[0xc];
    int frames;
    char p10[0x374 - 0x10];
    int cur;
};
struct D5SmkH {
    D5Smk *smk;
    void f530f00() __asm__("__ZN4D2Sh9smk_frameEv");
    void f531030() __asm__("__ZN4D2Sk9smk_closeEv");
};
struct D5Sub {
    void f482230() __asm__("__ZN4E2Tk9main_tickEv");
    void f4b4200() __asm__("__ZN4G7Nb7f4b4200Ev");
    void tooltip_tick() __asm__("__ZN5G4CUi12tooltip_tickEv");
    void f4b2fb0() __asm__("__ZN4G7Tk7f4b2fb0Ev");
    void snd_play_faith_music(int pl) __asm__("__ZN4G7Mu20snd_play_faith_musicEi");
};
struct D5Ui {
    char p000[0x26c];
    char lom_gap_0[212]; unsigned hwnd;
    char lom_gap_1[4]; unsigned hdlg;
    unsigned haccel;
    char p278[0x920 - 0x278];
    char lom_gap_2[40]; D5Sub music;
    char p924[0x18fc - 0x924];
    char lom_gap_3[435]; int f18fc;
    char p1900[4];
    int f1904;
    char p1908[0x1cd8 - 0x1908];
    char lom_gap_4[40]; D5SmkH smkh;
    int smkOn;
    char lom_gap_5[4]; char p1ce0[0x22ecc - 0x1ce0];
    char lom_gap_6[92]; int f22ecc;
    char p22ed0[0x232a4 - 0x22ed0];
    char lom_gap_7[600]; int sel;
    char p232a8[0x23590 - 0x232a8];
    int kind[1];
    char p23594[0x2531c - 0x23594];
    char lom_gap_8[16]; D5Sub tick;
    char p25320[0x25354 - 0x25320];
    char lom_gap_9[11]; int f25354;
    char lom_gap_10[4]; char p25358[0x25630 - 0x25358];
    char lom_gap_11[296]; int f25630;
    unsigned deadline;
    char p25638[0x25644 - 0x25638];
    char lom_gap_12[12]; D5Sub pulse;
    char p25648[0x257e4 - 0x25648];
    char lom_gap_13[227]; int slots[4][50];
    int f4ffdd0() __asm__("__ZN5G10Fd21win_get_top_dialog_idEv");
    void f4fffc0(int v) __asm__("__ZN5G10Lp16win_close_dialogEj");
    void f4fe1b0() __asm__("__ZN5G10Tk11tick_4fe1b0Ev");
    void f48a1b0() __asm__("__ZN6G5GsAZ20net_process_messagesEv");
    void app_pump_frame();
char lom_gap_14[512]; };
void f48a510() __asm__("__Z21send_heartbeat_packetv");
void __cdecl f4b6e80(int) __asm__("__Z24time_pulsed_check_4b6e80i");
extern int g_583558;
extern char str_received_wm_quit[];
void D5Ui::app_pump_frame()
{
    D5Msg msg;
    if (smkOn == 0) {
        pulse.f482230();
        if (app_quit_flag != 0)
            return;
        f4b6e80(g_583558);
    }
    if (app_quit_flag != 0)
        return;
    if (deadline > 0 && GetTickCount() >= deadline) {
        int v = f4ffdd0();
        f4fffc0(v);
    }
    if (smkOn != 0) {
        smkh.f530f00();
        while (h54d354(smkh.smk) != 0)
            ;
        if (smkh.smk->cur == smkh.smk->frames - 1)
            smkh.f531030();
    }
    if (f1904 != 0 && f18fc == 1) {
        if (*(int *)((char *)this + sel * 0x400 + (146212)) == 2)
            music.snd_play_faith_music(sel);
        else
            music.f4b4200();
    }
    if (f25354 == 1 || f25354 == 2)
        tick.tooltip_tick();
    if (f22ecc != 0)
        f4fe1b0();
    int *p = &slots[0][0];
    for (int i = 4; i != 0; i--) {
        if (*p != 0)
            ((D5Sub *)p)->f4b2fb0();
        p += (82);
    }
    if (f25630 > 0) {
        f48a510();
    } else {
        f48a1b0();
        if (app_quit_flag != 0)
            return;
    }
    while (PeekMessageA(&msg, 0, 0, 0, 1) != 0) {
        if (TranslateAcceleratorA((void *)(unsigned long)lom_cld(8, &(hwnd)), (void *)(unsigned long)haccel, &msg) == 0) {
            if (msg.message == 0x12) {
                OutputDebugStringA(str_received_wm_quit);
                app_quit_flag = 1;
            }
            if (hdlg == 0 || IsDialogMessageA((void *)(unsigned long)hdlg, &msg) == 0) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
    }
}
