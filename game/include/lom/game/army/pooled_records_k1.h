extern "C" int f539660(const void *, int, int, void *);
extern "C" int f5397f0(void *, int, int, void *);
extern int save_version;
namespace g2dr_ns { extern int g_5aa12c; }
using namespace g2dr_ns;
struct G2dNode {
    int w[7];
    G2dNode *next;
    G2dNode();
    ~G2dNode();
    int unit_effect_load(void *fp);
    int unit_effect_save(void *fp);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G2dPool.h"
extern G2dPool g_5d2f50;
#include "../records/G2dRec.h"
#include "../../types/g2dk2.h"
struct G2dK3 : G2dRec {
    char lom_gap_0[4]; int cnt[12];
    G2dNode *head[6];
    int ncols;
    G2dK3();
    ~G2dK3();
    void *f44b9b0(unsigned fl);
    int f44ba50(G2dNode *src, int slot);
    int f44bad0(void *fp);
    int f44bbc0(void *fp);
};
