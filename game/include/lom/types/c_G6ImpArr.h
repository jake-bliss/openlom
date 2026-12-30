#pragma once

struct G6Imp {
    int kind;
    void *p;
};

struct G6ImpArr_c {
    int cnt;
    G6Imp *p;
    G6Imp *graphic_slot_at(int i) __asm__("__ZN8G6ImpArr15graphic_slot_atEi");
    int graphic_find_free_slot() __asm__("__ZN8G6ImpArr22graphic_find_free_slotEv");
};
