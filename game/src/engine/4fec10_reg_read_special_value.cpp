#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(unsigned long key, const char *sub, unsigned long opt, unsigned long sam, unsigned long *out);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(unsigned long key, const char *name, unsigned long *res, unsigned long *type, unsigned char *data, unsigned long *cb);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(unsigned long key);
#include "../../include/lom/direct.h"
extern char str_reg_key_setup_special[];
extern char str_reg_value_special[];
unsigned long __cdecl reg_read_special_value()
{
    unsigned long h;
    unsigned long cb = 4;
    unsigned long type;
    unsigned long val;
    if (RegOpenKeyExA(0x80000002, str_reg_key_setup_special, 0, 0xf003f, &h) != 0)
        return 0;
    RegQueryValueExA(h, str_reg_value_special, 0, &type, (unsigned char *)&val, &cb);
    RegCloseKey(h);
    return val;
}
