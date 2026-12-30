#pragma once

struct G4CGfx {
    void display_restore_primary() __asm__("__ZN6G4CGfx23display_restore_primaryEv");
    void *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv");
    void display_unlock_back_buffer(void *) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi");
    void *display_lock_render_buffer() __asm__("__ZN6G4CGfx26display_lock_render_bufferEv");
    void display_unlock_render_buffer(void *) __asm__("__ZN6G4CGfx28display_unlock_render_bufferEPi");
};
