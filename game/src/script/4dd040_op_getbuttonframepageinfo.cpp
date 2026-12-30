#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct __attribute__((aligned(8))) LomPage4dd040 { void *pix; int w, gap0, h, gap1, pitch, gap2; void *pal; int flags, gap3; void *z18; char *name; };
static_assert(__builtin_offsetof(LomPage4dd040, w) == 8 && __builtin_offsetof(LomPage4dd040, h) == 16 && __builtin_offsetof(LomPage4dd040, name) == 56, "page record");
struct LomFrame4dd040 { LomPage4dd040 *page; };
struct LomButton4dd040 { LomFrame4dd040 *frame[2]; int rect[16]; int flags; };
#endif
void __cdecl op_getbuttonframepageinfo(GameScript *vm)
{
    int a;
    struct { int junk; float fc; int pad[2]; } T;
    ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &T.junk, &T.fc)) {
        vm->raise_error(0xe);
        return;
    }
    int *obj = ((B492db0_d2 *)imp_table)->graphic_get_button_frame(a);
    if (!obj) {
        vm->set_error_message(g_572850);
        return;
    }
#ifdef __LP64__
    LomButton4dd040 *btn = (LomButton4dd040 *)obj;
    for (int k = 0; k < 2; k++) {
        int x = 0, y = 0;
        char *s = g_579274;
        LomFrame4dd040 *q = btn->frame[k];
        if (q) {
            LomPage4dd040 *r = q->page;
            if (r) {
                x = r->w;
                y = r->h;
                if (r->name) s = r->name;
            }
        }
#else
    int **pp = (int **)obj;
    for (int k = 2; k != 0; k--, pp++) {
        int x = 0, y = 0;
        char *s = g_579274;
        int *q = *pp;
        if (q) {
            int *r = (int *)*q;
            if (r) {
                x = r[1];
                y = r[2];
                char *t = (char *)r[7];
                if (t) s = t;
            }
        }
#endif
        VM_PUSH_LOCALVAL(vm, 1, x);
        VM_PUSH_LOCALVAL(vm, 1, y);
        VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(s));
    }
#ifdef __LP64__
    int f = (btn->flags & 1) ? -1 : 0;
#else
    int f = (obj[0x12] & 1) ? -1 : 0;
#endif
    VM_PUSH_LOCALVAL(vm, 1, f);
}
