#pragma once

#include "rect4.h"

struct ViewCell {
    short x, y;
    int u;
};


struct C517;
struct E4V11;

struct ViewCam {
    char pad_000[8]; int field_4; char pad_n12[64];
    int f48;
    char pad_4c[4];
    int f50;
    char pad_58[4]; float field_58; float field_5c; float field_60; char pad_n104[320];
    int f1a4;
    int f1a8;
    int field_1ac;
    int f1b0;
    int f1b4;
    int field_1b8; int field_1bc; int field_1c0; int field_1c4; int field_1c8; int field_1cc; int field_1d0; int field_1d4; int field_1d8;
    int f1dc;
    int f1e0;
    int f1e4;
    int f1e8;
    int f1ec;
    int f1f0;
    char pad_1f4[8];
    int f1fc;
    int f200;
    int field_204; int field_208; int field_20c; char pad_204[4];
    int f214;
    int f218;
    char pad_21c[16 + 8];
    int dx[9];
    int dy[9];
    char pad_274[80]; char field_2a4[1]; char pad_n721[131071];
    int f202a4;
    int f202a8;
    ViewCell **rows;
    int f202b0;
    int f202b4;
    int f202b8;
    int f202bc;
    int cw;
    int ch;
    int f202c8;
    void f469b10(C517 *) __asm__("__ZN6G3KCam20camera_project_pointEPf");
    void f512350(int, int) __asm__("__ZN5Sc5129fn_512350Eii");
    void map_view_update_vertex(int, int) __asm__("__ZN4S51722map_view_update_vertexEii");
    void f469b10(E4V11 *) __asm__("__ZN6G3KCam20camera_project_pointEPf");
    void f511510() __asm__("__ZN5E4Geo7f511510Ev");
    int map_view_project_and_light_vertices(int) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
    int view_scroll_blit(char) __asm__("__ZN4Q7Vw16view_scroll_blitEc");
};

#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(ViewCam, f1a4) == 424, "");
static_assert(__builtin_offsetof(ViewCam, f1b0) == 436, "");
static_assert(__builtin_offsetof(ViewCam, f1dc) == 480, "");
static_assert(__builtin_offsetof(ViewCam, f1fc) == 512, "");
static_assert(__builtin_offsetof(ViewCam, f48) == 76, "");
static_assert(__builtin_offsetof(ViewCam, f50) == 84, "");
static_assert(__builtin_offsetof(ViewCam, f214) == 536, "");
static_assert(__builtin_offsetof(ViewCam, f218) == 540, "");
static_assert(__builtin_offsetof(ViewCam, dx) == 568, "");
static_assert(__builtin_offsetof(ViewCam, dy) == 604, "");
static_assert(__builtin_offsetof(ViewCam, f202a4) == 131792, "");
static_assert(__builtin_offsetof(ViewCam, rows) == 131800, "");
static_assert(__builtin_offsetof(ViewCam, f202b0) == 131808, "");
static_assert(__builtin_offsetof(ViewCam, cw) == 131824, "");
static_assert(__builtin_offsetof(ViewCam, ch) == 131828, "");
static_assert(__builtin_offsetof(ViewCam, f202c8) == 131832, "");
static_assert(sizeof(ViewCam) == 131840, "");
#pragma clang diagnostic pop
#endif
