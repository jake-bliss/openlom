#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern const char msg_invalid_spell_knowledge_access[];
int G8Bs::f4bee50(int n)
{
    if (n < 1)
        return 0;
    int w = (n + 0x1f) >> 5;
    if (data != 0 && ((cnt + 0x1f) >> 5) != w) {
        if (data != 0)
            f53385e(data, eng_dbg_file, 0x3eb, 0);
        data = 0;
        lom_cst(8, &(cnt),  (0));
    }
    if (data == 0) {
        data = (int *)(LOM_UNSHIFTED("src/eng/4bee50_bs_alloc_4bee50.cpp:15: al: allocation of unknown size"), eng_dbg_alloc(w * 4, eng_dbg_file, 0x3fa, 0));
        if (data == 0)
            return 0;
    }
    int i = 0;
    if (0 < w) {
        do {
            i++;
            data[i - 1] = 0;
        } while (i < w);
    }
    lom_cst(8, &(cnt),  (n));
    return 1;
}
