#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/pooled_records.h"
extern "C" int sprintf(char *, const char *, ...);
extern "C" void *fopen(const char *, const char *) __asm__("_lom_crt_fopen");
extern "C" int fclose(void *);
extern char shared_string_buffer[];
extern char g_5572f0[];
extern char str_fopen_rb[];
struct G2dBig {
    G2dBig() __asm__("__ZN5ArmyCC1Ev");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void rd(void *fp);
    char pad[0x5dc - 4];
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[912]; };
struct G2dVArmyD {
    G2dBig *obj;
    char p04[0x48 - 4];
    int f48, unit_count, f50, f54;
    char a58[0x2a0];
    void virtual_army_load_default(int n);
};
void G2dVArmyD::virtual_army_load_default(int n)
{
    sprintf(shared_string_buffer, g_5572f0, n);
    void *fp = fopen(shared_string_buffer, str_fopen_rb);
    if (fp) {
        f5397f0(a58, 0x2a0, 1, fp);
        g_5aa12c = save_version;
        obj = new G2dBig;
        obj->rd(fp);
        if (save_version >= 0x67) {
            f5397f0(&f54, 4, 1, fp);
            f5397f0(&unit_count, 4, 1, fp);
            f5397f0(&f50, 4, 1, fp);
            f5397f0(&f48, 4, 1, fp);
        }
        fclose(fp);
    }
}
