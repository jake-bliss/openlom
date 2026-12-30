#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern char g_557c1c[];
extern int __stdcall f470bc0(int, int, int, int, int, int) __asm__("__Z25snet_callback_create_gameiiiiii");
extern int __stdcall f470c30(int, int, int, int, int, int) __asm__("__Z20snet_callback_false5iiiii");
int J1Sigs2::f46fe60(int h)
{
    int r = 0;
    int a[15];
    memset(a, 0, 0x3c);
    a[4] = save_version;
    int b[4];
    memset(b, 0, 16);
    a[6] = 0x10;
    b[0] = 0x10;
    b[1] = (int)this + 0x104;
    int d[20];
    memset(d, 0, 0x50);
    d[2] = (int)g_584d54;
    a[0] = 0x3c;
    a[1] = (int)&g_557c1c;
    a[3] = 0x44545354;
    d[0] = 0x50;
    d[3] = (int)f4704d0;
    d[5] = (int)f470bc0;
    d[10] = (int)f470c30;
    if (f53387c(h, a, b, d, 0))
        r = 1;
    return r;
}
