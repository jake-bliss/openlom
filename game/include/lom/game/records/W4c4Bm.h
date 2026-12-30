#pragma once
struct __attribute__((aligned(8))) W4c4Bm {
    int d[8]; LOM_PAD(16);
    W4c4Bm(void *s) { f4950c0(s); }
    ~W4c4Bm() { surface_memory_bytes -= 0x20; surface_free(); }
    void f4950c0(void *s) __asm__("__ZN4G6PlC1EP5G6Dds");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f4946d0(int a, int b, int c, int d_, int e) __asm__("__ZN4D4Ln17surface_draw_lineEiiiii");
char lom_gap_0[32]; };
