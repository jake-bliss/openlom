#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G11El {
    char pad[0x14];
    ~G11El() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G11Ar {
    char pad[0x70];
    char lom_gap_0[64]; G11El *arr;
    int n;
    void ai_free_region_data();
};
void G11Ar::ai_free_region_data()
{
    if (arr) {
        delete[] arr;
        arr = 0;
    }
    n = 0;
}
