#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
int J1Sigs2::sigs_session_receive_message(unsigned char *m)
{
    int r;
    OutputDebugStringA("CSigs::ReceiveNetworkMessage() called: ERROR!\r\n");
    int n = ((J1Ni4eb170 *)sigs_session)->net_sigs_receive_tcp((char *)m, 0x105, (int *)((LOM_UNSHIFTED("src/eng/46f760_sigs_session_receive_message.cpp:8: +: object of unknown layout"), m + 0x108)));
    if (n > 0) {
        r = 0;
        *(int *)((LOM_UNSHIFTED("src/eng/46f760_sigs_session_receive_message.cpp:11: +: object of unknown layout"), m + 0x10c)) = f2c4;
        ++*(int *)((LOM_UNSHIFTED("src/eng/46f760_sigs_session_receive_message.cpp:12: +: object of unknown layout"), m + 0x108));
        *(int *)((LOM_UNSHIFTED("src/eng/46f760_sigs_session_receive_message.cpp:13: +: object of unknown layout"), m + 0x101)) = n;
    } else {
        r = 1;
    }
    return r;
}
