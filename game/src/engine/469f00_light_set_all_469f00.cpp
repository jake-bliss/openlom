#include "../../include/lom/unit.h"
extern int camera_preset_matrix;
extern int g_5577f4;
extern int g_557820;
extern int g_557834;
struct G3DLt {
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
    int pad[20];
    int f54;
    int pad2[3];
    int f64;
    int pad3[4];
    int f78;
    void light_set_all_469f00(int v);
};
void G3DLt::light_set_all_469f00(int v)
{
    camera_preset_matrix = f78 = f64 = f54 = v;
    g_5577f4 = f54;
    g_557820 = f54;
    g_557834 = f54;
    upd();
}
