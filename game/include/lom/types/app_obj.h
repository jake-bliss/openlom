#pragma once

#include "res_mgr.h"
#include "rect4.h"
#include "gfx_surf.h"
#include "res_slot.h"
#include "win_rec.h"
#include "view_cam.h"

struct GameScript;
struct D5Ar;
struct L5Un;
struct G11Pq;

struct AppRgHead {
    int f00;
    int f04;
    int f08;
    int f0c;
    char *f10;
    void dirty_region_add_rect(Rect4) __asm__("__ZN7G4CClip21dirty_region_add_rectE5G4CRc");
};

struct AppObj : ResMgr {
    WinRec *win_get_dialog(unsigned) __asm__("__ZN5G10Tb14win_get_dialogEj");
    char pad_000[16]; int field_8; char name[260]; char pad_n280[40]; char *field_110; int field_114; int field_118; int field_11c; int field_120; int field_124; char pad_n348[4]; int field_128; char pad_n356[4]; int field_12c; char pad_n364[4];
    struct { char b[100]; } f134;
    char pad_1d8[140];
    int f1ac;
    char pad_264[20];
    int f1b8;
    char pad_27c[4];
    struct { char b; } f1c0;
    char pad_281[187]; int field_268;
    void *f26c;
    unsigned int hdlg; unsigned int haccel;
    struct { char b; } f278;
    char pad_351[7]; int field_27c; char pad_n860[1052]; int field_68c; char pad_n1916[44]; int field_6b0; int field_6b4;
    int f6b8;
    char pad_7b4[20]; int field_6d0; char pad_n1996[4]; int field_6d4; char pad_n2004[582];
    unsigned short f91a;
    union {
        unsigned f91c;
        struct {
            unsigned short pad_91c;
            unsigned short f91e;
        };
    };
    struct { char b[5500]; } f920;
    char pad_1fac[28]; int smkOn; char pad_n8124[3876];
    ViewCam f2be8;
    char pad_end_view[32]; unsigned int field_22ec4; unsigned int field_22ec8; int field_22ecc; char pad_n143884[16]; int field_22ee0; int field_22ee4; int field_22ee8; int field_22eec; int field_22ef0; int field_22ef4; int field_22ef8; signed char field_22efc; char pad_n143928[15];
    AppRgHead f22f08;
    Rect4 f22f1c;
    AppRgHead f22f2c;
    Rect4 f22f40;
    AppRgHead f22f50;
    Rect4 f22f64;
    AppRgHead f22f74;
    Rect4 f22f88;
    char pad_232e8[80]; int field_22fe0; int field_22fe4; int field_22fe8; int field_22fec; int field_22ff0; char pad_n144204[112]; int field_23064; char pad_n144320[80];
    struct GameScript * f23090;
    char pad_23418[1056];
    int sel;
    union {
        ResSlot f232a8[8];
        struct {
            char pad_slot0[0x2e8];
            int f23590[1];
        };
    };
    char pad_2583c[56];
    int f252e0;
    char pad_25878[64];
    WinRec * f25318;
    char pad_258c0[64]; int field_25354; char pad_n153860[868]; int field_25598; int cap;
    WinRec * f255a0;
    char pad_255a8[144]; int depth; unsigned int deadline; char field_25638; char pad_n154897[559]; char buf[100]; int field_257e0; int slots[4][50]; char pad_n156360[520]; int field_25b08; char pad_n156884[4]; int field_25b0c; char pad_n156892[372]; int field_25c28; char pad_n157268[29780]; int field_2a63c; char pad_n187052[100];
    int f2a698;

    int edit_mode_set(int) __asm__("__ZN5G4CBb13edit_mode_setEi");
    GfxSurf *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv");
    void display_unlock_back_buffer(GfxSurf *) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi");
    void f500650(Rect4) __asm__("__lom_abi_9092bb7100");
    int move_cost_501520(D5Ar *, int) __asm__("__ZN4D5Mv16move_cost_501520EP4D5Ari");
    int ui_event_5017d0(int, int, int) __asm__("__ZN4L5Hc15ui_event_5017d0Eiii");
    void f500bf0(int, int) __asm__("__ZN5E3Cur21ui_update_edge_scrollEii");
    void f5041a0(int, int) __asm__("__ZN4E4Cu7f5041a0Eii");
    void f500f40(int, int, int) __asm__("__ZN4D5Hv15ui_hover_500f40Eiii");
    void f501200(int, int, int) __asm__("__ZN4D5Hc15ui_click_501200Eiii");
    void f502eb0(int, int, int, int) __asm__("__ZN4E3Mw15mouse_up_502eb0Eiiii");
    void f503040(int) __asm__("__ZN4D1Us8ui_stateEi");
    int f501520(L5Un *, int) __asm__("__ZN4D5Mv16move_cost_501520EP4D5Ari");
    void ui_enum_open_dialogs(G11Pq *, unsigned, int *) __asm__("__ZN5G11Pa20ui_enum_open_dialogsEP5G11PqjPi");
    char *vm_pop_string_505f50(unsigned *) __asm__("__ZN5G11Vh20vm_pop_string_505f50EPj");
    int scene_switch_5000f0(int) __asm__("__ZN4D5Sc19scene_switch_5000f0Ei");
};

#ifdef __LP64__
static_assert(sizeof(AppRgHead) == 24, "");
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(AppObj, f1b8) == 632, "");
static_assert(__builtin_offsetof(AppObj, f22f08) == 143944, "");
static_assert(__builtin_offsetof(AppObj, f22f08.f0c) == 143956 && __builtin_offsetof(AppObj, f22f08.f10) == 143960, "");
static_assert(__builtin_offsetof(AppObj, f22f1c) == 143968, "");
static_assert(__builtin_offsetof(AppObj, f22f2c) == 143984, "");
static_assert(__builtin_offsetof(AppObj, f22f50) == 144024 && __builtin_offsetof(AppObj, f22f74) == 144064, "");
static_assert(__builtin_offsetof(AppObj, f22f40) == 144008, "");
static_assert(__builtin_offsetof(AppObj, f22f64) == 144048, "");
static_assert(__builtin_offsetof(AppObj, f22f88) == 144088, "");
static_assert(__builtin_offsetof(AppObj, f23090) == 144400, "");
static_assert(__builtin_offsetof(AppObj, sel) == 145464, "");
static_assert(__builtin_offsetof(AppObj, f232a8) == 145468, "");
static_assert(__builtin_offsetof(AppObj, f252e0) == 153716, "");
static_assert(__builtin_offsetof(AppObj, f25318) == 153784, "");
static_assert(__builtin_offsetof(AppObj, f255a0) == 154736, "");
static_assert(__builtin_offsetof(AppObj, f2a698) == 187152, "");
static_assert(__builtin_offsetof(AppObj, f1ac) == 608, "");
static_assert(__builtin_offsetof(AppObj, f1b8) == 632, "");
static_assert(__builtin_offsetof(AppObj, f26c) == 832, "");
static_assert(__builtin_offsetof(AppObj, f6b8) == 1968, "");
static_assert(__builtin_offsetof(AppObj, f134) == 368, "");
static_assert(__builtin_offsetof(AppObj, f1c0) == 640, "");
static_assert(__builtin_offsetof(AppObj, f278) == 848, "");
static_assert(__builtin_offsetof(AppObj, f91a) == 2586, "");
static_assert(__builtin_offsetof(AppObj, f91c) == 2588, "");
static_assert(__builtin_offsetof(AppObj, f91e) == 2590, "");
static_assert(__builtin_offsetof(AppObj, f920) == 2592, "");
static_assert(__builtin_offsetof(AppObj, f2be8) == 12000, "");
static_assert(sizeof(ViewCam) + 12000 <= 143968, "");
#pragma clang diagnostic pop
#endif
