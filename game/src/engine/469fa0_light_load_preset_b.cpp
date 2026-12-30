extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
struct G3DBlk {
    int v[16];
};
extern G3DBlk g_557820;
struct G3DHub {
    void f519b30(int) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
};
extern G3DHub g_5876d0;
struct G3DV64 {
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
    G3DBlk blk;
    void light_load_preset_b();
};
void G3DV64::light_load_preset_b()
{
    blk = g_557820;
    upd();
    g_5876d0.f519b30(1);
}
