#pragma once
struct W2Tip {
    void tooltip_reset() __asm__("__ZN5G4CUi13tooltip_resetEv");
    void cursor_show_system() __asm__("__ZN5G4CUi18cursor_show_systemEv");
    void drag_box_start() __asm__("__ZN5G4CUi14drag_box_startEv");
    void drag_box_stop() __asm__("__ZN5G4CUi13drag_box_stopEv");
    void tooltip_hide() __asm__("__ZN5G4CUi12tooltip_hideEv");
    void cursor_set_visible(int a) __asm__("__ZN11J1Obj4718b018cursor_set_visibleEi");
};
