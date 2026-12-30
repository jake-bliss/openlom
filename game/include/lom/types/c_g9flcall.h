#pragma once

struct G9FlCall {
    void scenario_flags_reset() __asm__("__ZN4G9Fl20scenario_flags_resetEv");
    void scenario_flags_read(void *) __asm__("__ZN4G9Fl19scenario_flags_readEPv");
    void scenario_flags_write(void *) __asm__("__ZN4G9Fl20scenario_flags_writeEPv");
    int f4c9070(int) __asm__("__ZN4G9Fl7f4c9070Ej");
};
