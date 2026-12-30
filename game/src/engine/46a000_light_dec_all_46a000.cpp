#include "../../include/lom/unit.h"
extern int camera_preset_matrix;
extern int g_5577f4;
extern int g_557820;
extern int g_557834;
extern float g_54d810;
extern float g_54d814;
struct G3ELt {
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
    float f54;
    int pad2[3];
    int f64;
    int pad3[4];
    int f78;
    void light_dec_all_46a000(char c);
};
void G3ELt::light_dec_all_46a000(char c)
{
    if (c != 0)
        f54 = f54 - g_54d810;
    else
        f54 = f54 - g_54d814;
    int v = *(int *)&f54;
    f64 = v;
    f78 = v;
    camera_preset_matrix = v;
    g_5577f4 = *(int *)&f54;
    g_557820 = *(int *)&f54;
    g_557834 = *(int *)&f54;
    upd();
}
