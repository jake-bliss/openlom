#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char net_msg_dtor_done[];
extern char net_msg_dtor_cleanup_done[];
extern char net_msg_dtor_start[];
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern "C" void lom_sdtor_G7Ni(void *, unsigned) __asm__("__ZN4G7Sd25net_interface_scalar_dtorEh");
void G7Ni::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_G7Ni(this, lom_fl); }
G7Ni::~G7Ni()
{
    OutputDebugStringA((const char *)&net_msg_dtor_start);
    net_interface_cleanup();
    OutputDebugStringA((const char *)&net_msg_dtor_cleanup_done);
    if (g_5cd364 != 0) {
        CloseHandle((void *)g_5cd364);
        g_5cd364 = 0;
    }
    OutputDebugStringA((const char *)&net_msg_dtor_done);
}

__asm__(".weak_definition __ZTV4G7Ni");
