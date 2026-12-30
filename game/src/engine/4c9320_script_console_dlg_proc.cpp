#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
extern char script_console_history_line_fmt[], g_584d60[], g_5a9e04[];
extern "C" __declspec(dllimport) int __stdcall GetDlgItemTextA(void *h, int id, char *buf, int n);
extern "C" __declspec(dllimport) int __stdcall SetDlgItemInt(void *h, int id, unsigned v, int s);
extern "C" __declspec(dllimport) int __stdcall RedrawWindow(void *h, const void *r, void *rg, unsigned fl);
extern "C" char *f53ae60(const char *s, int c);
extern "C" char *f53b350(char *buf, int n, void *fp);
extern "C" void f53a790(const char *s);
struct E2Dl {
    void cursor_show_system() __asm__("__ZN5G4CUi18cursor_show_systemEv");
};
struct E2Dg {
    char *f4c9920() __asm__("__Z7f4c9920v");
};
int __stdcall script_console_dlg_proc(void *h, unsigned msg, unsigned w, int l)
{
    char buf[100];
    char buf2[152];
    int wr = -1;
    unsigned *p, *q;
    char *r, *e, *g;
    char c;
    G9Lx *vm, *v2, *v3;
    int old, iw;
    unsigned short hi;
    void *fp;
    unsigned sel, n;
    switch (msg) {
    case 3:
        ShowWindow(h, 0);
        ShowWindow(h, 5);
        return 0;
    case 6:
        iw = w & 0xffff;
        if (iw != 0) {
            if (iw > 0 && iw <= 2)
                g_584d58 = (int)h;
            return 1;
        }
        g_584d58 = 0;
        return 1;
    case 0xf:
        ((G9Rs *)&g_584ae8)->display_present_back_buffer();
        RedrawWindow(h, 0, 0, 0x405);
        return 0;
    case 0x10:
        ShowWindow(h, 0);
        g_584d58 = 0;
        ((G9Rs *)&g_584ae8)->display_present_back_buffer();
        return 0;
    case 0x110:
        SendDlgItemMessageA(h, 0x3ea, 0x184, 0, 0);
        SendDlgItemMessageA(h, 0x3ea, 0x194, 0x280, 0);
        SendDlgItemMessageA(h, 1000, 0xc5, 100, 0);
        return 1;
    case 0x111:
        hi = w >> 16;
        switch (w & 0xffff) {
        case 0x3ea:
            if (hi != 1)
                return 1;
            sel = SendDlgItemMessageA(h, 0x3ea, 0x188, 0, 0);
            if (sel == 0xffffffff)
                return 1;
            n = SendDlgItemMessageA(h, 0x3ea, 0x18a, 0, 0);
            if ((int)n <= 0)
                return 1;
            if (n >= 0x96)
                return 1;
            SendDlgItemMessageA(h, 0x3ea, 0x189, sel, (int)buf2);
            g = f53ae60(buf2, 0x3e);
            if (g == 0)
                return 1;
            SendDlgItemMessageA(h, 1000, 0xc, 0, (int)g + 1);
            return 1;
        case 0x3ec:
            SendDlgItemMessageA(h, 0x3ea, 0x184, 0, 0);
            return 1;
        case 1000:
        case 0x3ed:
            GetDlgItemTextA(h, 1000, buf, 100);
            if (f53ae60(buf, 13) == 0)
                return 1;
            SendDlgItemMessageA(h, 1000, 0xc, 0, (int)g_579274);
            p = (unsigned *)buf;
            if (*(char *)p != 0) {
                do {
                    c = *(char *)p;
                    q = p;
                    if (c >= ' ') {
                        p = LOM_I2P(unsigned *, LOM_P2I(p) + 1);
                    } else {
                        while (c != 0) {
                            *(char *)q = *LOM_I2P(char *, LOM_P2I(q) + 1);
                            c = *LOM_I2P(char *, LOM_P2I(q) + 1);
                            q = LOM_I2P(unsigned *, LOM_P2I(q) + 1);
                        }
                    }
                } while (*(char *)p != 0);
                if (buf[0] != 0 && *(G9Lx **)&game_script_vm != 0) {
                    vm = *(G9Lx **)&game_script_vm;
                    if ((short)w != 0x3ed) {
                        f53a090(buf2, (char *)script_console_history_line_fmt, *(int *)((char *)vm + (172)) - *(int *)((char *)vm + (168)), buf);
                        wr = SendDlgItemMessageA(h, 0x3ea, 0x180, 0, (int)buf2);
                        vm->f4d4a10((unsigned *)buf);
                    }
                    v2 = *(G9Lx **)&game_script_vm;
                    old = v2->err;
                    v2->err = 0;
                    v2->aux = 0;
                    if (old == 0x16)
                        PostMessageA(h, 0x10, 0, 0);
                    fp = f539610(((E2Dg *)g_584d60)->f4c9920(), (char *)str_fopen_rb);
                    if (fp != 0) {
                        buf[0] = 0;
                        r = f53b350(buf, 100, fp);
                        while (r != 0) {
                            e = f53ae60(buf, 13);
                            if (e != 0)
                                *e = 0;
                            wr = SendDlgItemMessageA(h, 0x3ea, 0x180, 0, (int)buf);
                            r = f53b350(buf, 100, fp);
                        }
                        f5394d0(fp);
                        f53a790(((E2Dg *)g_584d60)->f4c9920());
                    }
                    v3 = *(G9Lx **)&game_script_vm;
                    SetDlgItemInt(h, 0x3ee, *(int *)((char *)v3 + (172)) - *(int *)((char *)v3 + (168)), 0);
                    SendDlgItemMessageA(h, 0x3ea, 0x186, wr, 0);
                }
            }
            RedrawWindow(h, 0, 0, 0x405);
            return 1;
        default:
            return 1;
        }
    case 0x200:
        ((E2Dl *)g_5a9e04)->cursor_show_system();
        break;
    }
    return 0;
}
