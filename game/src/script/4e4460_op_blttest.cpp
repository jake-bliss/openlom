#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#ifdef __LP64__
struct LomBltVT {
    void *pad0[25];
    long (__stdcall *f64)(W4b4Surf *, int *rect, int *desc, int flags, int ev);
    void *pad1[6];
    long (__stdcall *f80)(W4b4Surf *, void *p);
};
#define LOM_LOCKVT(s) ((LomBltVT *)(s)->vt)
#else
#define LOM_LOCKVT(s) ((s)->vt)
#endif
void __cdecl op_blttest(GameScript *vm)
{
    int rect[4];
    int desc[0x1b];
    W4b4Surf *s = (W4b4Surf *)win_primary_surface;
    memset(desc, 0, sizeof(desc));
    desc[0] = 0x6c;
    if (!ddraw_check_result(LOM_LOCKVT(s)->f64(s, 0, desc, 1, 0), g_572a4c))
        return;
#ifdef __LP64__
    void *bits;
    __builtin_memcpy(&bits, &desc[10], sizeof(bits));
#else
    void *bits = (void *)desc[9];
#endif
    memset(bits, 0xff, desc[2] * desc[3] * 2);
    ddraw_check_result(LOM_LOCKVT(s)->f80(s, bits), g_572a30);
    int i;
    rect[1] = 0;
    rect[3] = 99;
    for (i = 0; i < 100; i += 2) {
        rect[2] = i + 1;
        rect[0] = i;
        W4b4Surf *d = (W4b4Surf *)win_primary_surface;
        if (d->vt->f1c(d, i, 0, win_back_surface, rect, 0) == (long)0x887601c2) {
            ((W2Res *)&g_res)->display_restore_primary();
            d = (W4b4Surf *)win_primary_surface;
            d->vt->f1c(d, i, 0, win_back_surface, rect, 0);
        }
    }
    rect[0] = 0;
    rect[2] = 99;
    for (i = 100; i < 200; i += 2) {
        rect[3] = i + 1;
        rect[1] = i;
        W4b4Surf *d = (W4b4Surf *)win_primary_surface;
        if (d->vt->f1c(d, 0, i, win_back_surface, rect, 0) == (long)0x887601c2) {
            ((W2Res *)&g_res)->display_restore_primary();
            d = (W4b4Surf *)win_primary_surface;
            d->vt->f1c(d, 0, i, win_back_surface, rect, 0);
        }
    }
}
