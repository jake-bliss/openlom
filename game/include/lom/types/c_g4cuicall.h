#pragma once

struct G4CUiCall {
    int cursor_drag_box_active() __asm__("__ZN5G4CUi22cursor_drag_box_activeEv");
    void cursor_set_type(unsigned) __asm__("__ZN5G4CUi15cursor_set_typeEj");
    unsigned f472df0(unsigned, int) __asm__("__lom_abi_2b12a9cf15");
    void drag_box_stop() __asm__("__ZN5G4CUi13drag_box_stopEv");
    void tooltip_hide() __asm__("__ZN5G4CUi12tooltip_hideEv");
    void cursor_show_system() __asm__("__ZN5G4CUi18cursor_show_systemEv");
    unsigned f500e00(int, int) __asm__("__lom_abi_544b12f89a");
};
