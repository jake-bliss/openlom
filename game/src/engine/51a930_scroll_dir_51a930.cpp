#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/video/events_video.h"
struct D2Scr {
    virtual void vp_();
    int dir;
    char pad8[0x1a4 - 8];
    int px;
    int py;
    char pad1ac[0x1dc - 0x1ac];
    int sx;
    int sy;
    char pad1e4[0x214 - 0x1e4];
    int lock;
    void f5195c0(char d) __asm__("__ZN4D5Vw21map_view_start_scrollEc");
};
struct E4GBase : D2Scr {
    virtual void v9();
};
#ifdef __LP64__
extern "C" int lom_native_scroll_due(void);
#endif
void E4GBase::v9()
{
#ifdef __LP64__
    int held = -1;
#endif
    if (lock == 0) {
        if (D2CAM->f51a850() && dir >= 0) {
            int x = px - g_573b10[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5716752 + lom_ix(dir) * 4) - 5745036) / 4)] * sx;
            int y = py - g_573b30[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5716784 + lom_ix(dir) * 4) - 5745068) / 4)] * sy;
            switch (ui_edge_scroll_dir) {
            case 0:
                if (y > g_5a79d4)
                    dir = -1;
                break;
            case 1:
                if (y > g_5a79d4 && x >= g_5a79c8)
                    dir = 2;
                else if (y <= g_5a79d4 && x < g_5a79c8)
                    dir = 0;
                else if (y > g_5a79d4 && x < g_5a79c8)
                    dir = -1;
                break;
            case 4:
                if (y < g_5a79cc)
                    dir = -1;
                break;
            case 3:
                if (y < g_5a79cc && x >= g_5a79c8)
                    dir = 2;
                else if (y >= g_5a79cc && x < g_5a79c8)
                    dir = 4;
                else if (y < g_5a79cc && x < g_5a79c8)
                    dir = -1;
                break;
            case 2:
                if (x < g_5a79c8)
                    dir = -1;
                break;
            case 6:
                if (x > g_5a79d0)
                    dir = -1;
                break;
            case 7:
                if (y > g_5a79d4 && x <= g_5a79d0)
                    dir = 6;
                else if (y <= g_5a79d4 && x > g_5a79d0)
                    dir = 0;
                else if (y > g_5a79d4 && x > g_5a79d0)
                    dir = -1;
                break;
            case 5:
                if (y < g_5a79cc && x <= g_5a79d0)
                    dir = 6;
                else if (y >= g_5a79cc && x > g_5a79d0)
                    dir = 4;
                else if (y < g_5a79cc && x > g_5a79d0)
                    dir = -1;
                break;
            }
        }
        ui_edge_scroll_dir = (char)dir;
        if (ui_edge_scroll_dir >= 0)
#ifdef __LP64__
            if (!lom_native_scroll_due()) {
                held = dir;
                ui_edge_scroll_dir = -1;
            } else
#endif
            f5195c0(ui_edge_scroll_dir);
    }
    D2CAM->f504ce0(1, 1);
#ifdef __LP64__
    if (held >= 0)
        ui_edge_scroll_dir = (char)held;
#endif
}

__asm__(".weak_definition __ZTV7E4GBase");
