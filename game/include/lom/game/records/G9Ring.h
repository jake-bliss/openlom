#pragma once
struct G9Ring {
    int head; int  tail; int  cap; char lom_gap_0[4]; int  esz;
    char *buf;
    char *tmp;
    void ring_queue_reset();
    int f5262b0() __asm__("__ZN6G12Set7f5262b0Ev");
    void ring_queue_sort(int (*cmp)(char *, char *));
    void ring_queue_set_head(int h);
    int ring_queue_push(void *p);
    int ring_queue_pop(void *p);
    char *ring_queue_iter_next(int *i);
    char *f4c4cf0();
    int ring_queue_count();
};
