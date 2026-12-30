#include "../../include/lom/unit.h"
extern void(__stdcall *g_54d0f8)(const char *);
#include "../../include/lom/direct.h"
extern char g_573a7c[];
struct Td50c3e0 {
    int h() __asm__("__ZN4TspX17tsprite_tu_50cf40Ev");
};
struct L50c3e0 {
    Td50c3e0 *m(int) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern L50c3e0 g_5cd304;
extern "C" void *lom_byte_at(void *, long); struct T50c3e0 {
    virtual void v0() __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj");
    virtual void v1() __asm__("__ZN7Holder66vslot1Eii");
    virtual void v2() __asm__("__ZN7Holder66vslot2Eii");
    virtual void v3() __asm__("__ZN7Holder66vslot3EPi");
    virtual void v4() __asm__("__ZN7Holder66vslot4Elii");
    virtual void v5() __asm__("__ZN5Cls506vslot5Eiii");
    virtual void v6() __asm__("__ZN7Holder66vslot6Ei");
    virtual void v7() __asm__("__ZN7Holder66vslot7Ev");
    char p[0x48 - 4];
    int f48;
    void a(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void b(int) __asm__("__ZN6Holder1fEi$51f95caa");
};
struct Cls50 : T50c3e0 {
    virtual void vslot11();
};
void Cls50::vslot11()
{
    Td50c3e0 *d = g_5cd304.m(*(int *)lom_byte_at(this, 144));
    if (d == 0) {
        g_54d0f8(g_573a7c);
        return;
    }
    a(d->h());
    b(0);
    v7();
}

__asm__(".weak_definition __ZTV5Cls50");
