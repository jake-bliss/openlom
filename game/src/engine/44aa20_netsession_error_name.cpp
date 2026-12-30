#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
extern char g_579160[];
const char *G2cNet::netsession_error_name(int hr)
{
    switch (hr) {
    case 0:
        return "Ok";
    case 0x80004005:
        return "Generic Error";
    case 0x80040110:
        return "CLASS_E_NOAGGREGATION";
    case 0x8007000e:
        return "DPERR_OUTOFMEMORY";
    case 0x80070057:
        return "Invalid Parameters";
    case 0x88770005:
        return "DPERR_ALREADYINITIALIZED";
    case 0x8877001e:
        return "Buffer Too Small";
    case 0x8877005a:
        return "DPERR_EXCEPTION";
    case 0x88770082:
        return "Invalid Object";
    case 0x88770096:
        return "Invalid Player";
    case 0x887700aa:
        return "DPERR_NOCONNECTION";
    case 0x887700be:
        return "No Messages";
    case 0x887700fa:
        return "DPERR_UNAVAILABLE";
    case 0x8877010e:
        return "Busy";
    case 0x88770406:
        return "DPERR_INVALIDINTERFACE";
    case 0x8877042e:
        return "DPERR_NOTLOBBIED";
    }
    sprintf(g_579160, "Unknown error: Hex: %x  Dec: %d Unsigned: %u", hr, hr, hr);
    return g_579160;
}
