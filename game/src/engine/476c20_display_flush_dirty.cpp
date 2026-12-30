#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
struct D1Rg : G4CQ {
    G4CRc clip;
    int dirty_region_add_rect(G4CRc r) __asm__("__ZN7G4CClip21dirty_region_add_rectE5G4CRc");
};
struct D1Gfx : G4CGfx {
    void display_blit_dirty_rects(D1Rg *rg) __asm__("__ZN4E1Ui24display_blit_dirty_rectsEP4E1RL");
    void display_flush_dirty();
};
void D1Gfx::display_flush_dirty()
{
    if (PF(this, int, 144204) != 0) {
        D1Rg *rg = (D1Rg *)((char *)this + (143944));
        if (rg->c != 0) {
            int total = rg->c + rg->n;
            int sl = rg->clip.l;
            struct { int t, r, b; } s3;
            s3.t = rg->clip.t;
            s3.r = rg->clip.r;
            s3.b = rg->clip.b;
            ENG_FREE(rg->data);
            rg->dirty_region_clear_fields();
            rg->clip.l = sl;
            rg->clip.t = s3.t;
            rg->clip.r = s3.r;
            rg->clip.b = s3.b;
            rg->data = (char *)eng_dbg_alloc(total * 0x10, eng_dbg_file, 0x3fa, 0);
            if (rg->data != 0)
                rg->a = total;
            display_present_back_buffer();
            return;
        }
        int a = PF(this, G4CWh, 848).f4c9810();
        G4CUi *u = (G4CUi *)((char *)this + (153792));
        if (a == 0)
            u->f471950();
        else
            u->cursor_show_system();
        int i, off = 0;
        int n = PF(this, int, 144144);
        for (i = 0; i < n; i++) {
            G4CRc *r = 0;
            if (off >= 0 && i < PF(this, int, 144144))
                r = (G4CRc *)(PF(this, char *, 144160) + off);
            rg->dirty_region_add_rect(*r);
            off += 0x10;
        }
        off = 0;
        n = PF(this, int, 153808);
        for (i = 0; i < n; i++) {
            G4CRc *r = 0;
            if (off >= 0 && i < PF(this, int, 153808))
                r = (G4CRc *)(PF(this, char *, 153824) + off);
            rg->dirty_region_add_rect(*r);
            off += 0x10;
        }
        display_blit_dirty_rects(rg);
        PF(this, int, 143944) = 0;
        PF(this, int, 143952) = 0;
        PF(this, int, 143956) = 0;
        PF(this, int, 144144) = 0;
        PF(this, int, 144152) = 0;
        PF(this, int, 144156) = 0;
        PF(this, int, 153808) = 0;
        PF(this, int, 153816) = 0;
        PF(this, int, 153820) = 0;
        if (a == 0)
            u->cursor_overlay_erase();
    }
}
