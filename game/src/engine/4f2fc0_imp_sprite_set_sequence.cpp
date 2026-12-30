#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
struct G10NItem {
    char x0[2];
    unsigned short n;
    G6Fr *ents;
};
struct G10Sp {
    unsigned char b0, b1, b2, b3;
    char xs[7];
    unsigned char b11;
    G10NItem *items;
};
struct G10NHdr {
    char x0[0x1a];
    unsigned short ngrp;
    char x1c[4];
    G10Sp *grps;
};
void G10Ob::imp_sprite_set_sequence(unsigned short a, int, unsigned short c)
{
    if (G2C(lom_iptr, 64) != 0) {
        G10NHdr *iv = (G10NHdr *)((G6ImpEnt *)G2C(char *, 64))->raw;
        if (iv->ngrp <= a)
            a = iv->ngrp - 1;
        G2C(unsigned, 60) &= 0xfffffeff;
        G2C(unsigned short, 72) = a;
        G2C(G10Sp *, 80) = iv->grps + a;
        if (c != 1000)
            imp_sprite_set_frame(imp_sprite_direction_frame(), c);
        else
            f4f2f70(imp_sprite_direction_frame());
        G10Sp *sp = G2C(G10Sp *, 80);
        G2C(unsigned short, 140) = (unsigned short)(sp->b3 << ((sp->b0 & 7) == 4));
        if (c == 0) {
            unsigned short r = (unsigned short)f4f3540(G2C(void *, 80), G2C(void *, 88));
            G2C(float, 96) = (float)r;
        }
        unsigned short u = *(unsigned short *)(G2C(char *, 88) + 2);
        if (G2C(float, 96) >= (float)u)
            G2C(float, 96) = (float)(unsigned short)(u - 1);
        G2C(float, 104) = (float)sp->b2;
        if (1 < sp->b11) {
            G6Fr *e1 = sp->items[sp->b11 >> 1].ents;
            G2C(unsigned, 32) = sp->items[0].ents->w;
            G2C(unsigned, 36) = e1->w;
            G2C(unsigned, 40) = e1->h - G2C(int, 32) / 2;
        }
    }
}
#else
struct G10Sp {
    unsigned char b0, b1, b2, b3;
    char pad[7];
    unsigned char b11;
    int *p12;
};
void G10Ob::imp_sprite_set_sequence(unsigned short a, int, unsigned short c)
{
    if (G2C(lom_iptr, 0x38) != 0) {
        int iv = *(int *)(G2C(lom_iptr, 0x38) + 8);
        if (*(unsigned short *)(iv + 0x1a) <= a)
            a = *(short *)(iv + 0x1a) - 1;
        G2C(unsigned, 0x34) &= 0xfffffeff;
        G2C(unsigned short, 0x3c) = a;
        iv = 0;
        if (G2C(lom_iptr, 0x38) != 0)
            iv = *(int *)(G2C(lom_iptr, 0x38) + 8);
        G2C(lom_iptr, 0x40) = *(int *)(iv + 0x1c) + a * 0x10;
        if (c != 1000)
            imp_sprite_set_frame(imp_sprite_direction_frame(), c);
        else
            f4f2f70(imp_sprite_direction_frame());
        unsigned char *q = G2C(unsigned char *, 0x40);
        G2C(unsigned short, 0x68) = (unsigned short)(q[3] << ((q[0] & 7) == 4));
        if (c == 0) {
            unsigned short r = (unsigned short)f4f3540(G2C(void *, 0x40), G2C(void *, 0x44));
            G2C(float, 0x48) = (float)r;
        }
        unsigned short u = *(unsigned short *)(G2C(lom_iptr, 0x44) + 2);
        if (G2C(float, 0x48) >= (float)u)
            G2C(float, 0x48) = (float)(unsigned short)(u - 1);
        G10Sp *sp = G2C(G10Sp *, 0x40);
        G2C(float, 0x50) = (float)sp->b2;
        if (1 < sp->b11) {
            int i1 = *(int *)((char *)sp->p12 + 4 + (sp->b11 >> 1) * 8);
            G2C(unsigned, 0x18) = *(unsigned short *)(*(int *)((char *)sp->p12 + 4) + 2);
            G2C(unsigned, 0x1c) = *(unsigned short *)(i1 + 2);
            G2C(unsigned, 0x20) = *(unsigned short *)(i1 + 4) - G2C(int, 0x18) / 2;
        }
    }
}
#endif
