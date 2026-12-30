#pragma once
struct J2Snet {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    char p04[0x100 - 4];
    char lom_gap_0[12]; int nplayers;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
