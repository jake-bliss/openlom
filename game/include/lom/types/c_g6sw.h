#pragma once

#include "rect4.h"

struct G6Sw {
    void imp_player_set_imp(void *) __asm__("__ZN4G6Sw18imp_player_set_impEP4G6Ho");
    int f49cb20(int *, int *, int, int) __asm__("__ZN4G6Sw7f49cb20EPiS0_ii");
    void imp_player_set_sequence(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void imp_player_set_heading(int) __asm__("__ZN4G6Sw22imp_player_set_headingEi");
    void imp_player_step_frame() __asm__("__ZN4G6Sw21imp_player_step_frameEv");
    void f49cc80(int *) __asm__("__ZN4G6Sw7f49cc80EPi");
    void *imp_player_get_surface() __asm__("__ZN4G6Sw22imp_player_get_surfaceEv");
    int imp_player_frame_count() __asm__("__ZN4G6Sw22imp_player_frame_countEv");
    Rect4 *sw_rect(Rect4 *, int, int) __asm__("__ZN4I5Sw7sw_rectEPiii");
    void imp_player_set_frame(int) __asm__("__ZN7T49db8020imp_player_set_frameEi");
    void f49dc60(int, int) __asm__("__ZN4G6Sw7f49dc60Eii");
    int core_pt_in_rect_49d840(int, int, int, int) __asm__("__ZN7T49d84022core_pt_in_rect_49d840Eiiii");
};
