#pragma once
struct G5Reg { int *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv"); void display_unlock_back_buffer(int *p) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi"); void f500650(G5Rect r) __asm__("__lom_abi_9092bb7100"); void f476c20() __asm__("__ZN5D1Gfx19display_flush_dirtyEv"); };
