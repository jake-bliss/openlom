#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
struct G7PoolObj {
    virtual void *vf0(int fl);
    char p[0x38];
    char lom_gap_0[56]; G7PoolObj *next;
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G7Guard { unsigned char a : 1; };
extern G7Guard g_5836d0;
struct G7PoolD {
    G7PoolObj *head;
    ~G7PoolD()
    {
        if (!g_5836d0.a) {
            g_5836d0.a = 1;
            G7PoolObj *n = head;
            while (n) {
                head = n->next;
                void *q = n->vf0(0);
                n = head;
                if (q) {
                    G7PoolObj::operator delete(q);
                    n = head;
                }
            }
            head = 0;
        }
    }
};
void __cdecl imp_pool_static_dtor()
{lom_destroy(((G7PoolD *)&g_5836f4));
}
