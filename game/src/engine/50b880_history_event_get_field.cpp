#include "../../include/lom/unit.h"
struct G11Qg8 {
    int w[8];
    int history_event_get_field(int i, int *out);
};
int G11Qg8::history_event_get_field(int i, int *out)
{
    switch (i) {
    case 0:
        *out = w[0];
        return 1;
    case 1:
        *out = w[1];
        return 1;
    case 2:
        *out = w[2];
        return 1;
    case 3:
        *out = w[3];
        return 1;
    case 4:
        *out = w[4];
        return 1;
    case 5:
        *out = w[5];
        return 1;
    case 6:
        *out = w[6];
        return 1;
    case 7:
        *out = w[7];
        return 1;
    default:
        return 0;
    }
}
