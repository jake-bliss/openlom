#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern char g_584d60[];
extern char g_5aa2f4[];
extern char g_5aa60c[];
extern char g_5aa614[];
void G4CUi::cursor_set_position(int x, int y)
{
    if ((f178 & 1) != 0) {
        if (f16c >= 0)
            f16c = ShowCursor(0);
    } else {
        if (((G4CWh *)&g_584d60)->f4c9810() != 0) {
            if (f16c < 0)
                f16c = ShowCursor(1);
        } else {
            G4CRc t[2];
            G4CClip *c = (G4CClip *)((char *)this + (16));
            ((int *)c)[0] = 0;
            ((int *)c)[2] = 0;
            ((int *)c)[3] = 0;
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (344)))->widget_get_rect(&t[0]));
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (432)))->widget_get_rect(&t[0]));
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (176)))->widget_get_rect(&t[0]));
            c->dirty_region_add_rect(*((G4CBox *)&g_5aa60c)->widget_get_rect(&t[0]));
            lom_iptr p = LOM_P2I(&g_5aa2f4);
#ifdef __LP64__
            int n = 4;
#endif
            do {
                if (*LOM_I2P(int *, p - ( 72 )) != 0) {
                    c->dirty_region_add_rect(*(LOM_I2P(G4CBox *, p))->widget_get_rect(&t[0]));
                    c->dirty_region_add_rect(*(LOM_I2P(G4CBox *, p + ( 160 )))->widget_get_rect(&t[1]));
                }
                p += (328);
#ifdef __LP64__
            } while (--n != 0);
#else
            } while (p < LOM_P2I(&g_5aa614));
#endif
            char *q = (char *)this + (584);
            for (int i = 4; i != 0; i--) {
                c->dirty_region_add_rect(*((G4CBox *)q)->widget_get_rect(&t[1]));
                q += (88);
            }
            *(volatile int *)&fec = x;
            *(volatile int *)&ff0 = y;
            if (f188 != 0) {
                int u = *(volatile int *)&fec;
                int v = f180;
                if (u < v) {
                    f18c = u;
                    f194 = v;
                } else {
                    f18c = v;
                    f194 = u;
                }
                u = *(volatile int *)&ff0;
                v = f184;
                if (u < v) {
                    f190 = u;
                    f198 = v;
                } else {
                    f190 = v;
                    f198 = u;
                }
            }
            f471950();
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (344)))->widget_get_rect(&t[1]));
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (432)))->widget_get_rect(&t[1]));
            c->dirty_region_add_rect(*((G4CBox *)((char *)this + (176)))->widget_get_rect(&t[1]));
            c->dirty_region_add_rect(*((G4CBox *)&g_5aa60c)->widget_get_rect(&t[1]));
            lom_iptr p2 = LOM_P2I(&g_5aa2f4);
#ifdef __LP64__
            int n2 = 4;
#endif
            do {
                if (*LOM_I2P(int *, p2 - ( 72 )) != 0) {
                    c->dirty_region_add_rect(*(LOM_I2P(G4CBox *, p2))->widget_get_rect(&t[1]));
                    c->dirty_region_add_rect(*(LOM_I2P(G4CBox *, p2 + ( 160 )))->widget_get_rect(&t[0]));
                }
                p2 += (328);
#ifdef __LP64__
            } while (--n2 != 0);
#else
            } while (p2 < LOM_P2I(&g_5aa614));
#endif
            char *q2 = (char *)this + (584);
            for (int i2 = 4; i2 != 0; i2--) {
                c->dirty_region_add_rect(*((G4CBox *)q2)->widget_get_rect(&t[1]));
                q2 += (88);
            }
            ((ResMgr *)&g_584ae8)->display_blit_dirty_rects(c);
            cursor_overlay_erase();
        }
    }
}
