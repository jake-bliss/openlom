#include "../../include/lom/unit.h"
#include "../../include/lom/types/surf_rec.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/lp64.h"
#define D4OX(t) (((lom_win *)(t))->f3c)
#define D4OY(t) (((lom_win *)(t))->f40)
#define D4KIDS(t) (((lom_win *)(t))->f4c)
#define D4N(t) (((lom_win *)(t))->f50)
#define D4FL(t) (((lom_win *)(t))->f04)
#define D4NEXT(t) ((D4Win *)(((lom_win *)(t))->f00))
#ifdef __LP64__
#define D4ETAG(e) LOM_UR_TAG(e, 0)
#define D4EPTR(e) ((int *)LOM_UR_VAL(e, 0))
#define D4ECNT(e) (((ScriptArray *)LOM_UR_VAL(e, 0))->count)
#else
#define D4ETAG(e) ((e)->fl)
#define D4EPTR(e) ((e)->ptr)
#define D4ECNT(e) (D4EPTR(e)[1])
#endif
typedef SurfRec D4WSurf;
struct D4WPix { D4WSurf *s; int x0, y0, w, h; };
struct D4WEnt { int p[4]; unsigned fl; int *ptr; };
struct D4WUn { void f4d09a0(unsigned a, int *b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi"); };
struct __attribute__((aligned(8))) D4WImp { int p[12]; char lom_gap_0[8]; int f30; int  f34; void tooltip_reset() __asm__("__ZN5G4CUi13tooltip_resetEv"); };
struct D4Win {
    void f48dc80(int a, unsigned b, int c) __asm__("__ZN5G5Win7f48dc80Eiji");
    unsigned dialog_item_hit_test(unsigned a, int b, int c, int d) __asm__("__ZN5G5Win20dialog_item_hit_testEjiii");
    void f48e470(int a, unsigned b, int c) __asm__("__ZN5E2Win9win_eventEiji");
    void dialog_item_set_focus(int a) __asm__("__ZN5G5Win21dialog_item_set_focusEi");
    D4WPix *dialog_background_image() __asm__("__ZN4G5Ui23dialog_background_imageEv");
#ifdef __LP64__
    lom_iptr dialog_item_at(int i) __asm__("__ZN4G5Ui14dialog_item_atEi");
#else
    D4WEnt *dialog_item_at(int i);
#endif
    int dialog_on_mouse(int a, unsigned x, int y);
};
extern int current_dialog_id, current_dialog_item_index, g_5d20a0, g_5aa080;
extern char *g_5aa088;
extern D4Win *dialog_focused_item;
extern D4WUn *game_script_vm;
extern D4WImp g_5a9e04;
int D4Win::dialog_on_mouse(int a, unsigned x, int y)
{
    int ne = a != 0x200;
    {
        current_dialog_id = -1;
        current_dialog_item_index = -1;
        this->f48dc80(a, x, y);
        for (int i = D4N(this) - 1; i >= 0; i--) {
            if (((D4Win *)(D4KIDS(this) + i * LOM_URSZ))->dialog_item_hit_test(x, y, D4OX(this), D4OY(this))) {
                int k = 0;
                if (g_5aa080 > 0) {
                    char *p = g_5aa088;
                    while (p != (char *)this) {
                        k++;
                        p += (224);
                        if (k >= g_5aa080) break;
                    }
                }
                current_dialog_id = k + 0x11000000;
                current_dialog_item_index = i;
                if (g_5a9e04.f30 != i || g_5a9e04.f34 != current_dialog_id) {
                    g_5a9e04.tooltip_reset();
                    if (game_script_vm != 0 && current_dialog_item_index != -1) {
                        D4WEnt *e = (D4WEnt *)this->dialog_item_at(current_dialog_item_index);
                        if ((char)D4ETAG(e) == 6 && (D4ETAG(e) & 0x100) == 0 && D4ECNT(e) > 0)
                            game_script_vm->f4d09a0(D4ETAG(e), D4EPTR(e), 0);
                    }
                    g_5a9e04.f30 = current_dialog_item_index;
                    g_5a9e04.f34 = current_dialog_id;
                }
                int off = i * LOM_URSZ;
                if (dialog_focused_item != (D4Win *)(D4KIDS(this) + off) && ne) {
                    if (dialog_focused_item) dialog_focused_item->dialog_item_set_focus(0);
                    dialog_focused_item = (D4Win *)(D4KIDS(this) + off);
                    dialog_focused_item->dialog_item_set_focus(1);
                }
                ((D4Win *)(D4KIDS(this) + off))->f48e470(a, x, y);
                return 1;
            }
        }
        if (g_5d20a0) g_5d20a0 = 0;
        D4WPix *pp = this->dialog_background_image();
        if (pp) {
            int dy = y - D4OY(this);
            int dx = x - D4OX(this);
            D4WSurf *s = pp->s;
            int v;
            if (s->f14 & 4) {
                if (dx < 0 || dy < 0 || dx >= pp->w || dy >= pp->h) v = -1;
                else v = *(unsigned short *)(s->f00 + ((pp->y0 + dy) * (s->f0c >> 1) + pp->x0 + dx) * 2);
            } else {
                if (dx < 0 || dy < 0 || dx >= pp->w || dy >= pp->h) v = -1;
                else v = *(unsigned char *)(s->f00 + (pp->y0 + dy) * s->f0c + pp->x0 + dx);
            }
            if (v > 0) return 1;
        }
        if ((D4FL(this) & 4) == 0) return 1;
        if (!D4NEXT(this)) return 0;
        return D4NEXT(this)->dialog_on_mouse(a, x, y);
    }
}
