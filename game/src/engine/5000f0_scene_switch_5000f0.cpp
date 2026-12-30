#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/app_obj.h"
#include "../../include/lom/types/gfx_surf.h"
#include "../../include/lom/types/c_g9tmcall.h"
#include "../../include/lom/types/c_g4cuicall.h"
struct D5Z0 {
    void f481610(int a) __asm__("__ZN10E2Gs48161013time_set_viewEi");
    void f4bc910() __asm__("__ZN4G8Tn7f4bc910Ev");
};
struct D5Q {
    void f524230() __asm__("__Z28unit_type_table_release_impsP7G12Pool");
    void f4af530() __asm__("__ZN7T4af53026missile_types_release_impsEv");
    void mount_types_release_imps() __asm__("__ZN4G7Ar24mount_types_release_impsEv");
    void f42e1b0() __asm__("__Z27aura_type_table_free_imagesP8G1DSpTab");
    void f43c2e0() __asm__("__ZN4Self30building_info_list_free_imagesEv");
    void f4f1890() __asm__("__ZN8G10EvArr22imp_release_all_4f1890Ev");
    void f50d110() __asm__("__ZN7T50d11014tsprite_50d110Ev");
};
extern int g_5733fc;
#ifdef __LP64__
struct D5Lo : G9TmCall {
    char p00[472];
    int ready;
};
#endif
struct D5Cb {
    void f4f76b0() __asm__("__ZN6Pool7614pool_tu_4f76b0Ev");
    void f4a90b0(int a) __asm__("__ZN10MapX4a90b09fn_4a90b0Ei");
    void region_map_label_connectivity();
};
struct D5Z1 {
    void path_request_submit(LOM_VPI a, int b) __asm__("__ZN6G4CCom19path_request_submitEPij");
};
#ifdef __LP64__
#define D5SB ((D5Z0 *)lom_gv_5aa12c)
#else
#define D5SB ((D5Z0 *)((char *)this + 0x25644))
#endif
int AppObj::scene_switch_5000f0(int mode)
{
    D5Z0 *tb = D5SB;
    int chg = 0;
    int i;
    int *p;
    GfxSurf *b;
    Rect4 t;
    tb->f481610(mode);
#ifdef __LP64__
    ((G4CUiCall *)lom_gv_5a9e04)->drag_box_stop();
#else
    ((G4CUiCall *)((char *)this + 0x2531c))->drag_box_stop();
#endif
    edit_mode_set(0);
    if (g_5733fc == 8) {
        t = f22f1c;
        t.d = 0x17f;
        f22f64 = t;
        f22f40 = t;
        f22f88 = t;
    }
    if (mode == 8) {
        t = f22f1c;
        t.d = 0x1df;
        f22f64 = t;
        f22f40 = t;
        f22f88 = t;
    }
    chg = mode != g_5733fc;
    g_5733fc = mode;
    while (f25318 != 0) {
        WinRec *n = f25318;
        WinRec *nx = n->next;
        n->dialog_close(-1);
        f25318 = nx;
    }
    if (chg) {
#ifdef __LP64__
    ((D5Q *)lom_gv_5cd2ec)->f524230();
    ((D5Q *)lom_gv_5cd2f8)->f4af530();
    ((D5Q *)lom_gv_5cd328)->mount_types_release_imps();
    ((D5Q *)lom_gv_5cd334)->f42e1b0();
    ((D5Q *)lom_gv_5cd310)->f43c2e0();
    ((D5Q *)lom_gv_5aee6c)->f4f1890();
    ((D5Q *)lom_gv_5cd304)->f50d110();
#else
        ((D5Q *)((char *)this + 0x48804))->f524230();
        ((D5Q *)((char *)this + 0x48810))->f4af530();
        ((D5Q *)((char *)this + 0x48840))->mount_types_release_imps();
        ((D5Q *)((char *)this + 0x4884c))->f42e1b0();
        ((D5Q *)((char *)this + 0x48828))->f43c2e0();
        ((D5Q *)((char *)this + 0x2a384))->f4f1890();
        ((D5Q *)((char *)this + 0x4881c))->f50d110();
#endif
    }
    if (mode == 1 || mode == 3) {
        p = f23590;
        for (i = 8; i != 0; i--) {
            *p = mode;
            p += 0x100;
        }
    } else {
        ((ResSlot *)((char *)this + sel * 0x400 + (145468)))->f52d6f0(mode);
        p = f23590;
        for (i = 8; i != 0; i--) {
            if (*p == 1 || *p == 3)
                *p = mode;
            p += 0x100;
        }
    }
    b = display_lock_back_buffer();
    if (b != 0) {
        memset(b->data, 0, b->h * b->w);
        display_unlock_back_buffer(b);
        Rect4 r;
        r.a = 0;
        r.b = 0;
        r.c = b->f04 - 1;
        r.d = b->w - 1;
        f500650(r);
    }
    if (mode != 8) {
#ifdef __LP64__
        ((D5Cb *)lom_gv_5ae974)->f4f76b0();
#else
        ((D5Cb *)((char *)this + 0x29e8c))->f4f76b0();
#endif
        tb->f4bc910();
#ifdef __LP64__
        ((D5Cb *)lom_gv_5ae958)->f4a90b0(*(int *)((char *)this + sel * 0x400 + (145468)));
        if ((mode != 3 || g_583100 != 2) && ((D5Lo *)lom_gv_5aef04)->ready == 0)
            ((D5Lo *)lom_gv_5aef04)->region_map_label_connectivity();
#else
        ((D5Cb *)((char *)this + 0x29e70))->f4a90b0(*(int *)((char *)this + sel * 0x400 + 0x232a8));
        if ((mode != 3 || g_583100 != 2) && *(int *)((char *)this + 0x2a5d4) == 0)
            ((D5Cb *)((char *)this + 0x2a41c))->region_map_label_connectivity();
#endif
    }
    if (f23090 != 0) {
        f23090->error_code = 0;
        f23090->error_aux = 0;
        f23090->exec_value(*(unsigned *)((char *)this + ( ( lom_ix ( mode * 8 ) - 0 ) / 8 * 16 + 0 ) + ( 144408 )), LOM_SVSTORED(*(int *)((char *)this + ( ( lom_ix ( mode * 8 ) - 0 ) / 8 * 16 + 0 ) + ( 144416 ))));
    }
    ((D5Z1 *)tb)->path_request_submit(0, 0);
    return 1;
}
