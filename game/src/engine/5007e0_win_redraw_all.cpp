#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/types/c_g4cclip.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
extern int surface_memory_bytes, g_583650, debug_step_blit_flags;
struct __attribute__((aligned(8))) E3Cl {
    char p00[0x20];
    E3Cl()
    {
        surface_memory_bytes = surface_memory_bytes + 0x20;
        surface_clear_fields();
    }
    ~E3Cl()
    {
        surface_memory_bytes = surface_memory_bytes - 0x20;
        surface_free();
    }
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void surface_set_sub_rect(Rect4 *, Rect4 *) __asm__("__ZN4G6Pl20surface_set_sub_rectEPS_Pi");
#ifdef __LP64__
                    
#endif
char lom_gap_0[32]; };
struct E3Rc : Rect4 {};
struct E3Sv {
    int l, t, r, b;
    E3Sv(const E3Rc &o)
    {
        g_583650 = g_583650 + 0x10;
        l = o.a;
        t = o.b;
        r = o.c;
        b = o.d;
    }
    ~E3Sv() { g_583650 = g_583650 - 0x10; }
};
struct E3Nd {
    E3Nd *next;
    void dialog_redraw_items(unsigned long, int) __asm__("__ZN5G5Win19dialog_redraw_itemsEii");
    Rect4 *dialog_bounds(Rect4 *) __asm__("__ZN5G5Win13dialog_boundsEP6G5Rect");
    void dialog_paint(void *) __asm__("__ZN5G5Win12dialog_paintEP6G5Surf");
};
struct E3Ar : G4CClip {
    int n;
    char p04[8];
    int f0c;
    Rect4 *p;
    Rect4 *at(int i)
    {
        if (i < 0 || i >= n)
            return 0;
        return p + i;
    }
};
struct E3Ar2 {
    void f4779b0(Rect4, int) __asm__("__lom_abi_de10afd9c8");
};
struct E3Wd {
    char p00[0x22f08];
    char lom_gap_0[832]; E3Ar a;
    char p1c[0x22f50 - 0x22f1c];
    char lom_gap_1[4]; int f22f50; int  f22f54; int  f22f58; int  f22f5c;
    char p60[0x22fbc - 0x22f60];
    char lom_gap_2[12]; E3Ar b;
    char pd0[0x22fe0 - 0x22fd0];
    E3Rc clip;
    int f22ff0; int  f22ff4;
    char pf8[0x25318 - 0x22ff8];
    char lom_gap_3[584]; E3Nd *head;
    char p1c2[0x25640 - 0x2531c];
    char lom_gap_4[316]; int f25640;
    Rect4 *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv");
    void display_unlock_back_buffer(Rect4 *) __asm__("__ZN6G4CGfx26display_unlock_back_bufferEPi");
    int win_redraw_all(int);
};
int E3Wd::win_redraw_all(int force)
{
    if (f22ff4 == 0)
        return 1;
    E3Nd *n = head;
    if (n == 0)
        return 0;
    if (force != 0)
        f25640 = 1;
    if (a.f0c != 0)
        f25640 = 1;
    if (f25640 == 0) {
        unsigned long t = GetTickCount();
        for (E3Nd *p = n; p != 0; p = p->next)
            p->dialog_redraw_items(t, 1);
    }
    Rect4 *rg = display_lock_back_buffer();
    if (rg == 0)
        return 0;
    if (f25640 != 0) {
        f22f50 = 0;
        f22f58 = 0;
        f22f5c = 0;
    }
    E3Nd *last;
    for (E3Nd *p = head; p != 0; p = p->next)
        last = p;
    for (;;) {
        E3Nd *cur = last;
        if (cur == 0)
            break;
        GetTickCount();
        if (f25640 == 0) {
            struct {
                int pad[2];
                Rect4 tmp;
            } ft;
            f22ff0 = 1;
            Rect4 ck = *cur->dialog_bounds(&ft.tmp);
            E3Cl lc;
            E3Sv sv(clip);
            int cnt = b.n;
            for (int i = 0; i < cnt; i++)
                a.dirty_region_add_rect(*b.at(i));
            int na = a.n;
            for (int j = 0; j < na; j++) {
                Rect4 *p = a.at(j);
                int l = p->a;
                if (l < ck.a)
                    l = ck.a;
                int t = p->b;
                if (t < ck.b)
                    t = ck.b;
                int r = p->c;
                if (r >= ck.c)
                    r = ck.c;
                int bt = p->d;
                if (bt >= ck.d)
                    bt = ck.d;
                if (l <= r && t <= bt) {
                    lc.surface_set_sub_rect(rg, p);
                    clip.a = p->a;
                    clip.b = p->b;
                    clip.c = p->c - p->a + 1;
                    clip.d = p->d - p->b + 1;
                    cur->dialog_paint(&lc);
                    if (debug_step_blit_flags & 4) {
                        Rect4 q;
                        q.a = l;
                        q.b = t;
                        q.c = r;
                        q.d = bt;
                        ((E3Ar2 *)&g_584ae8)->f4779b0(q, 0xff00);
                    }
                }
            }
            clip.a = sv.l;
            clip.b = sv.t;
            clip.c = sv.r;
            clip.d = sv.b;
            f22ff0 = 0;
        } else {
            cur->dialog_paint(rg);
        }
        GetTickCount();
        if (cur == head)
            break;
        E3Nd *q2 = head;
        do {
            last = q2;
            if (last == 0)
                break;
            q2 = last->next;
        } while (last->next != cur);
    }
    display_unlock_back_buffer(rg);
    f25640 = 0;
    return 1;
}
