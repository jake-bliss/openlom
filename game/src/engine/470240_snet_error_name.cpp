#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
char *__stdcall snet_error_name(int code)
{
    const char *name = 0;
    switch (code) {
    case 0x8510006a:
        name = "SNET_ERROR_INVALID_PLAYER";
        break;
    case 0x85100066:
        name = "SNET_ERROR_GAME_ALREADY_STARTED";
        break;
    case 0x85100067:
        name = "SNET_ERROR_GAME_FULL";
        break;
    case 0x85100068:
        name = "SNET_ERROR_GAME_NOT_FOUND";
        break;
    case 0x85100069:
        name = "SNET_ERROR_GAME_TERMINATED";
        break;
    case 0x8510006b:
        name = "SNET_ERROR_NO_MESSAGES_WAITING";
        break;
    case 0x8510006e:
        name = "SNET_ERROR_NOT_IMPLEMENTED";
        break;
    case 0x85100070:
        name = "SNET_ERROR_NOT_IN_GAME";
        break;
    case 0x85100073:
        name = "SNET_ERROR_NOT_REGISTERED";
        break;
    case 0x85100077:
        name = "SNET_ERROR_REQUIRES_UPGRADE";
        break;
    case 0x85100078:
        name = "SNET_ERROR_STILL_ACTIVE";
        break;
    case 0x85100079:
        name = "SNET_ERROR_VERSION_MISMATCH";
        break;
    case 0x8:
        name = "SNET_ERROR_NOT_ENOUGH_MEMORY";
        break;
    case 0x36:
        name = "SNET_ERROR_NETWORK_BUSY";
        break;
    case 0x44:
        name = "SNET_ERROR_TOO_MANY_NAMES";
        break;
    case 0x57:
        name = "SNET_ERROR_INVALID_PARAMETER";
        break;
    case 0xa4:
        name = "SNET_ERROR_MAX_THRDS_REACHED";
        break;
    case 0xb7:
        name = "SNET_ERROR_ALREADY_EXISTS";
        break;
    case 0x120:
        name = "SNET_ERROR_NOT_OWNER";
        break;
    case 0x4b4:
        name = "SNET_ERROR_BAD_PROVIDER";
        break;
    case 0x4c6:
        name = "SNET_ERROR_NO_NETWORK";
        break;
    case 0x4c7:
        name = "SNET_ERROR_CANCELLED";
        break;
    case 0x4d0:
        name = "SNET_ERROR_HOST_UNREACHABLE";
        break;
    case 0x8ca:
        name = "SNET_ERROR_NOT_CONNECTED";
        break;
    }
    if (name == 0) {
        sprintf(g_5831f0, "Unknown error: Hex: %x  Dec: %d Unsigned: %u", code, code, code);
        return g_5831f0;
    }
    sprintf(g_5831f0, "Error name=%s: Hex: %x  Dec: %d Unsigned: %u", name, code, code, code);
    return g_5831f0;
}
