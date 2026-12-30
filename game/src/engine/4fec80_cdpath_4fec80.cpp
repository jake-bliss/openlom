#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(unsigned long key, const char *sub, unsigned long opt, unsigned long sam, unsigned long *out);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(unsigned long key, const char *name, unsigned long *res, unsigned long *type, unsigned char *data, unsigned long *cb);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(unsigned long key);
#include "../../include/lom/direct.h"
extern char str_reg_key_setup_cdpath[];
extern char str_reg_value_cdpath[];
#ifdef __LP64__
extern "C" void lom_bypass_log(const char *);
#endif
struct D1Cp {
    char p[0x110];
    char lom_gap_0[48]; unsigned char *f110;
    void __fastcall cdpath();
};
void D1Cp::cdpath()
{
    unsigned long h;
    unsigned long type;
    unsigned long cb;
    if (RegOpenKeyExA(0x80000002, str_reg_key_setup_cdpath, 0, 0xf003f, &h) == 0) {
        if (f110 != 0)
            eng_dbg_free(f110, eng_dbg_file, 0x3f6, 0);
        f110 = (unsigned char *)eng_dbg_alloc(0x104, eng_dbg_file, 0x3fa, 0);
        cb = 0x104;
        long r = RegQueryValueExA(h, str_reg_value_cdpath, 0, &type, f110, &cb);
        RegCloseKey(h);
        if (r != 0) {
            if (f110 != 0)
                eng_dbg_free(f110, eng_dbg_file, 0x3f6, 0);
            f110 = 0;
        }
    }
#ifdef __LP64__
    if (f110 == 0) {
        f110 = (unsigned char *)eng_dbg_alloc(0x104, eng_dbg_file, 0x3fa, 0);
        f110[0] = '.';
        f110[1] = 0;
        lom_bypass_log("cd path registry value absent, using .");
    }
#endif
}
