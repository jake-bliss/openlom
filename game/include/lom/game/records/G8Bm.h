#pragma once
struct G8Bm {
    int a0; int  a4; int  a8; char lom_gap_0[4]; int  ac;
    char *a10;
    char *a14;
    G8Bm *ring_queue_ctor();
    int ring_queue_init(int w, int h);
    void ring_queue_free() __asm__("__ZN4G9Rb15ring_queue_freeEv");
    void ring_queue_dtor_thunk();
};
