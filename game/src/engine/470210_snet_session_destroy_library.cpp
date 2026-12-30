#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
void J1Sigs2::snet_session_destroy_library()
{
    ((J1SessBase *)this)->f4b8b90();
    OutputDebugStringA("Before StormDestroy()\r\n");
    f533894();
    OutputDebugStringA("After StormDestroy()\r\n");
    ((J1SessBase *)this)->net_interface_cleanup();
}
