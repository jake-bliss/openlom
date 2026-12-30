#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
void J1Sigs2::snet_session_log_unprocessed_message(unsigned char *m)
{
    char b1[100];
    char b2[500];
    sprintf(b1, "Type=%d", (LOM_UNSHIFTED("src/eng/470f70_snet_session_log_unprocessed_message.cpp:7: []: object of unknown layout"), m[4]));
    sprintf(b2, "%d received unprocessed message from %x length %ld: %s\r\n", f120, *(int *)((LOM_UNSHIFTED("src/eng/470f70_snet_session_log_unprocessed_message.cpp:8: +: object of unknown layout"), m + 0x108)), *(int *)((LOM_UNSHIFTED("src/eng/470f70_snet_session_log_unprocessed_message.cpp:8: +: object of unknown layout"), m + 0x101)), b1);
    ((J1Dbg *)this)->f5047d0(b2);
}
