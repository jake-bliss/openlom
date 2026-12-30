#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10Dt {
    virtual void v0();
    char p[0x1a8];
    int k1ac;
    char q[0x284 - 0x1b0];
    char lom_gap_0[8]; G6Pl m;
    ~G10Dt();
    void f519980() __asm__("__ZN5G11Fg25map_view_free_vertex_gridEv");
};
G10Dt::~G10Dt()
{
    k1ac += -0x202cc;
    f519980();
}
