#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern char g_557c1c[], g_557f8c[], g_557f98[], g_557f9c[], g_557fa8[];
extern int __stdcall f470bb0(int, int, int, int, int, int) __asm__("__Z19snet_callback_true7iiiiiii");
extern int __stdcall f470bc0(int, int, int, int, int, int) __asm__("__Z25snet_callback_create_gameiiiiii");
extern int __stdcall f470be0(int, int, int, int, int, int) __asm__("__Z19snet_callback_true8iiiiiiii");
extern int __stdcall f470bf0(int, int, int, int, int, int) __asm__("__Z19snet_callback_true4iiii");
extern int __stdcall f470c00(int, int, int, int, int, int) __asm__("__Z13cb_log_470c00iiii");
extern int __stdcall f470c20(int, int, int, int, int, int) __asm__("__Z19snet_callback_true3iii");
extern int __stdcall f470c30(int, int, int, int, int, int) __asm__("__Z20snet_callback_false5iiiii");
int J1Sigs2::f470c40(int idx)
{
    int r = 0;
    int a[15];
    unsigned long sz;
    int c[5];
    int b[4];
    int d[20];
    char buf[0x104];
    memset(a, 0, 0x3c);
    a[4] = (int)save_version;
    buf[0] = g_579274[0];
    memset(buf + 1, 0, 0x103);
    a[0] = 0x3c;
    a[1] = (int)g_557c1c;
    a[2] = (int)g_557fa8;
    a[3] = 0x44545354;
    a[6] = 4;
    a[7] = r;
    a[8] = r;
    sz = 0x104;
    GetComputerNameA(buf, &sz);
    memset(b, 0, 16);
    b[1] = (int)buf;
    b[0] = 0x10;
    memset(d, 0, 0x50);
    b[2] = (int)g_557f9c;
    d[2] = (int)g_584d54;
    memset(c, 0, 20);
    int s = (&f394)[idx];
    d[0] = 0x50;
    d[3] = (int)f4704d0;
    d[4] = (int)f470bb0;
    d[5] = (int)f470bc0;
    d[6] = (int)f470be0;
    d[7] = (int)f470bf0;
    d[8] = (int)f470c00;
    d[9] = (int)f470c20;
    d[10] = (int)f470c30;
    d[11] = (int)f470c30;
    c[0] = 0x14;
    c[1] = (int)g_557f98;
    c[2] = (int)g_557f8c;
    c[3] = r;
    c[4] = r;
    if (s)
        return f53389a(s, a, b, d, c);
    return r;
}
