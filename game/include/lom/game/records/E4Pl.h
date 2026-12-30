#pragma once
struct E4Pl {
    lom_iptr a0; int w; char lom_gap_0[4]; int  h; char lom_gap_1[4]; int  pitch; char lom_gap_2[4]; int  x10; char lom_gap_3[4]; int  flags; char lom_gap_4[4]; int  f18; char lom_gap_5[4]; int  f1c;
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    E4Pl()
    {
        surface_memory_bytes += 0x20;
        surface_clear_fields();
    }
    ~E4Pl()
    {
        surface_memory_bytes -= 0x20;
        surface_free();
    }
};
