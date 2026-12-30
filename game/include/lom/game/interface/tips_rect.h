#pragma once
 
#include "../records/E1Font.h"
#include "../../types/e1_records.h"
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(void *msg, void *hwnd, unsigned lo, unsigned hi, unsigned remove);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

#include "../records/E1Dr.h"
struct __attribute__((aligned(8))) E1RlM {
    char p[0x24];
    void dirty_region_draw_outlines(void *dr, int a) __asm__("__ZN5G4CRL26dirty_region_draw_outlinesEP5G4CDrj");
};

extern int g_583650;
struct E1Rc {
    int x, y, w, h;
    E1Rc() { g_583650 += 0x10; x = 0; y = 0; w = 0; h = 0; }
    E1Rc(int x_, int y_, int w_, int h_) { g_583650 += 0x10; x = x_; y = y_; w = w_; h = h_; }
    E1Rc(const E1Rc &o);
    ~E1Rc() { g_583650 -= 0x10; }
};

#include "../records/E1Cv.h"
#include "../../types/e1dd.h"
struct E1RL {
    int n, p4, p8, pc;
    E1Rect *r;
    void dirty_region_sort() __asm__("__ZN4G4CQ17dirty_region_sortEv");
};
struct E1Ui {
    char p0[0x3c];
    char lom_gap_0[12]; E1Font *font;
    char p40[0x50 - 0x40];
    E1Cv pl;
    char p70[0xa8 - 0x70];
    E1P2 pt;
    char pb0[0xcc - 0xb0];
    int fcc; int  fd0; int  fd4; int  fd8; int  fdc; int  fe0; int  fe4;
    char pe8[0x680 - 0xe8];
    char lom_gap_1[176]; E1Dd *p680;
    E1Dd *p684;
    E1Dd *p688;
    char p68c[0x22ff4 - 0x68c];
    char lom_gap_2[620]; int f22ff4;
    char p22ff8[0x4d5ac - 0x22ff8];
    char lom_gap_3[26376]; unsigned char f4d5ac;
    char p4d5ad[0x4d5cc - 0x4d5ad];
    char lom_gap_4[12]; int f4d5cc; int  f4d5d0;
    E1P2 *tooltip_compute_position(int *cnt, unsigned a, unsigned b, E1Rc r, int c);
    E1Rc tooltip_build_surface(unsigned a, unsigned b, char *s, int flag);
    void display_restore_primary() __asm__("__ZN6G4CGfx23display_restore_primaryEv");
    void f4779b0(E1Rect r, unsigned e) __asm__("__lom_abi_de10afd9c8");
    void display_blit_dirty_rects(E1RL *l);
};
