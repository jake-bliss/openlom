#pragma once
struct LfJ {
    int f0; char lom_gap_0[4]; int  f4;
    ScriptValue sv8;
    int f10; char lom_gap_1[4]; int  f14; char lom_gap_2[4]; int  f18;
    ScriptValue sv1c;
    short s24; short  s26;
    int f28; int  f2c; int  f30;
    ScriptValue sv34;
    int f3c; int  f40; int  f44; int  f48; int  f4c; int  f50; int  f54;
    LfJ *init() __asm__("__ZN5BldgJ18building_info_ctorEv");
    LfJ() { init(); }
    ~LfJ() { building_info_memory_bytes -= 0x58; }
};
