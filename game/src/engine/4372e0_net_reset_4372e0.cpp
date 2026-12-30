#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
#include "../../include/lom/direct.h"
void G2BNet::f4372e0()
{
    net_byte_queue_reset();
    EnterCriticalSection(cs);
    f40 = 0;
    LeaveCriticalSection(cs);
}
