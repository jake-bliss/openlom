#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
void G2cNet::netsession_log_unhandled_message(void *m)
{
    char type[0x64];
    char msg[0x1f4];
    const char *name;
    if (*(int *)((LOM_UNSHIFTED("src/eng/44af90_netsession_log_unhandled_message.cpp:7: +: object of unknown layout"), (char *)m + 0x108)) == 0xffff) {
        switch (*(unsigned *)m) {
        case 0x20:
            name = "DELETEGROUP";
            break;
        case 3:
            name = "CREATEPLAYERORGROUP";
            break;
        case 5:
            name = "DESTROYPLAYERORGROUP";
            break;
        case 7:
            name = "ADDPLAYERTOGROUP";
            break;
        case 0x31:
            name = "SESSIONLOST";
            break;
        case 0x21:
            name = "DELETEPLAYERFROMGROUP";
            break;
        case 0x484b:
            name = "CONNECT";
            break;
        case 0x101:
            name = "HOST";
            break;
        case 0x102:
            name = "SETPLAYERORGROUPDATA";
            break;
        case 0x103:
            name = "SETPLAYERORGROUPNAME";
            break;
        default:
            name = "Unknown System Message";
        }
    } else {
        sprintf(type, "Type=%d", *((LOM_UNSHIFTED("src/eng/44af90_netsession_log_unhandled_message.cpp:43: +: object of unknown layout"), (unsigned char *)m + 4)));
        name = type;
    }
    sprintf(msg, "%d received unprocessed message from %x length %ld: %s\r\n", G2C(int, 0x120), *(int *)((( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/44af90_netsession_log_unhandled_message.cpp:46: +: object of unknown layout" ) ; } } ) , ( char *)m + 0x108)) ,
            *(int *)((LOM_UNSHIFTED("src/eng/44af90_netsession_log_unhandled_message.cpp:47: +: object of unknown layout"), (char *)m + 0x101)), name);
    f5047d0(msg);
}
