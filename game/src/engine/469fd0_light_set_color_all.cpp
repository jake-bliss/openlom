#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g3dblk.h"
extern G3DBlk camera_preset_matrix;
extern G3DBlk g_557820;
struct G3DCV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void upd();
    int pad[0x18];
    int c0;
    char pad2[0x78 - 0x68];
    int c1;
    int light_set_color_all(int v);
};
int G3DCV::light_set_color_all(int v)
{
    c0 = v;
    int t = v;
    c1 = t;
    camera_preset_matrix.v[0] = v;
    camera_preset_matrix.v[5] = t;
    g_557820.v[0] = v;
    g_557820.v[5] = t;
    upd();
    return 1;
}
