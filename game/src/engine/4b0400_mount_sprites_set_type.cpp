#include "../../include/lom/unit.h"
#ifdef __LP64__
#endif
struct K4b0400 {
    int a() __asm__("__ZN7T4b0a4020mount_type_load_imp1Ev");
    int b() __asm__("__ZN7T4b0ab020mount_type_load_imp2Ev");
    int c() __asm__("__ZN7T4b0b2020mount_type_load_imp3Ev");
};
struct Lk4b0400 {
    K4b0400 *m(int) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern Lk4b0400 g_5cd328;
struct T4b0400 {
    K4b0400 *f0, *f4, *f8;
    void z() __asm__("__ZN5G7Tri18mount_sprites_freeEv");
    void s(K4b0400 **, int) __asm__("__lom_abi_4fc9e91e01");
    void mount_sprites_set_type(int id);
};
void T4b0400::mount_sprites_set_type(int id)
{
    K4b0400 *p = g_5cd328.m(id);
#ifdef __LP64__
#endif
    if (p == 0) {
        z();
        return;
    }
    s(&f0, p->a());
    s(&f4, p->b());
    s(&f8, p->c());
}
