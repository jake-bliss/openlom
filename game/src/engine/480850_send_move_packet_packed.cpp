#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#pragma pack(push, 1)
struct G5NibPkt {
    char h[0x21];
    int n;
    char p25[0x39 - 0x25];
    unsigned char nib[200];
};
#pragma pack(pop)
void __stdcall send_move_packet_packed(G5NibPkt *p)
{
    int i = 0;
    if (p->n > 0) {
        do {
            unsigned char b = p->nib[i];
            int j = i >> 1;
            if ((i & 1) == 0) {
                unsigned char d = p->nib[j];
                d = ((b ^ d) & 0xf) ^ d;
                p->nib[j] = d;
            } else {
                p->nib[j] = (b << 4) | (p->nib[j] & 0xf);
            }
            i++;
        } while (i < p->n);
    }
    for (; i < 400; i++) {
        int j = i >> 1;
        unsigned char b;
        if ((i & 1) == 0)
            b = p->nib[j] & 0xf0;
        else
            b = p->nib[j] & 0xf;
        p->nib[j] = b;
    }
    ((G5PktSink *)&g_res)->f489b70(p);
}
