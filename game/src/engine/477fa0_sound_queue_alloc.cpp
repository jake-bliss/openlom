#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
struct D1E4 {
    lom_iptr v;
    D1E4() __asm__("__lom_thisret___ZN5G4CT37f478900Ev");
    ~D1E4() __asm__("__lom_thisret___Z7f478910v");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct D1T3 : G4CT3 {
    int sound_queue_alloc(int n);
};
int D1T3::sound_queue_alloc(int n)
{
    if (n < 1)
        return 0;
    sound_queue_free_entries();
    c = LOM_P2I(new D1E4[n]);
    if (c == 0)
        return 0;
    lom_cst(8, &(a),  (n));
    b = 0;
    return 1;
}
