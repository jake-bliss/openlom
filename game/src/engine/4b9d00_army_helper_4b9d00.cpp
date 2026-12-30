#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_G8Hr.h"
struct L4b9d00 {
    short *m(int) __asm__("__ZN5G8Arr22sprite_ref_palette_getEi");
};
extern L4b9d00 g_5cd34c;
struct T4b9d00 : G8Hr_c {
    void s(char *, short *, int) __asm__("__ZN7P4b9b5018army_helper_4b9b50EPcPsi");
    void army_helper_4b9d00(char *a, int b, int c) __asm__("__ZN7T4b9d0018army_helper_4b9d00Elii");
};
void T4b9d00::army_helper_4b9d00(char *a, int b, int c)
{
    short *r = g_5cd34c.m(b);
    if (r == 0) {
        pool_release_ref_4b9b30();
        return;
    }
    s(a, r, c);
}
