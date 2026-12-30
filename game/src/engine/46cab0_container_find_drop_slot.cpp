#include "../../include/lom/unit.h"
extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/dragobj.h"
struct G3RQ {
    int p0;
    int f4;
    unsigned mask;
};
struct G3RSlot {
    int p0[4];
    unsigned fl;
    int p14[3];
    int id;
    int p24[7];
};
struct G3RSet {
    int f0;
    G3RSlot *arr;
    int f8;
    int n;
    char p10[0x38 - 0x10];
    char lom_gap_0[24]; int def;
    int x0;
    int y0;
    unsigned mode;
    int f46ba90() __asm__("__ZN9G3CImpKey12imp_lookup_cEv");
    int f46bab0() __asm__("__ZN11G3CImpKey1013imp_lookup_10Ev");
    int f46cca0(int, int) __asm__("__ZN7G4dsCtn3hitEii");
    int f46ca20(int) __asm__("__ZN6G3DSet16count_slots_maskEj");
    int f46ca50(int) __asm__("__ZN5G3GSl22has_flagged_slot_aheadEi");
    int f46c9d0(int) __asm__("__ZN5G3ESl15last_valid_slotEi");
    int container_slot_accepts_item(int, G3RQ *) __asm__("__ZN11J1Tab46cf7027container_slot_accepts_itemEiP11J1Req46cf70");
    int container_find_drop_slot(G3RQ *q, int x, int y);
};
extern int g_5a9e04;
extern int container_drag_current_x, container_drag_current_y, container_drag_press_x, container_drag_press_y;
extern unsigned container_drag_press_time;
int G3RSet::container_find_drop_slot(G3RQ *q, int x, int y)
{
    int r;
    if (LOM_DRAG(g_5a9e04) == LOM_DRAGKEY(this) && GetTickCount() - container_drag_press_time < 1000) {
        int adx = abs(container_drag_current_x - container_drag_press_x);
        int ady = abs(container_drag_current_y - container_drag_press_y);
        int m = ady;
        if (adx >= ady) m = adx;
        if (m < 4) return def;
    }
    r = n;
    if (x >= x0 && y >= y0 && x <= f46ba90() + x0 && y <= f46bab0() + y0) {
        if (mode & 0x10) {
            r = f46cca0(x, y);
            G3RSlot *s = (G3RSlot *)((char *)arr + r * 0x30);
            unsigned f = s->fl;
            if (f & q->mask) {
                if (s->id >= 0) return r;
                if ((f & 2) == 0) {
                    if (f & 0x10) return r;
                } else {
                    if (f46ca20(4) < 1) {
                        if (*(int *)((char *)arr + r * 0x30 - 0x10) >= 0) {
                            { int rr = f46c9d0(r); if (rr != f46c9d0(def)) return r; }
                        }
                    } else {
                        if (f46ca50(r) != 0) {
                            if (r == 1) return 1;
                            if (r == 6) return 6;
                            if (r == 0xb) return 0xb;
                            if (*(int *)((char *)arr + r * 0x30 - 0x10) >= 0) return r;
                        }
                    }
                }
            }
            return def;
        }
        if (mode & 8) {
            r = 0;
            if (n > 0) {
                int off = 0;
                do {
                    if (*(int *)((char *)arr + off + 0x20) == q->f4 && container_slot_accepts_item(r, q)) break;
                    r++;
                    off += 0x30;
                } while (r < n);
            }
        }
        if ((mode & 2) && r == n) {
            r = 0;
            if (n > 0) {
                do {
                    if (container_slot_accepts_item(r, q)) break;
                    r++;
                } while (r < n);
            }
        }
    }
    if (r == n) r = f46cca0(x, y);
    return r;
}
