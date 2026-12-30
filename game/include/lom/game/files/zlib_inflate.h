#pragma once
struct J4InflateState {
    int mode;
    union {
        J4Uint method;
        struct {
            J4Ulg was;
            J4Ulg need;
        } check;
        J4Uint marker;
    } sub;
    int nowrap;
    J4Uint wbits;
    struct J4InflateBlocks *blocks;
};

struct J4InflateBlocks {
    int mode;
    union {
        J4Uint left;
        struct {
            J4Uint table;
            J4Uint index;
            J4Uint *blens;
            J4Uint bb;
            void *tb;
        } trees;
        struct {
            void *tl;
            void *td;
            void *codes;
        } decode;
    } sub;
    char lom_gap_0[8]; J4Uint last;
    J4Uint bitk;
    J4Ulg bitb;
    J4Byte *window;
    J4Byte *end;
    J4Byte *read;
    J4Byte *write;
    J4Ulg (__cdecl *checkfn)(J4Ulg, const J4Byte *, J4Uint);
    J4Ulg check;
};

struct J4Huft {
    J4Byte exop;
    J4Byte bits;
    union {
        J4Uint base;
        struct J4Huft *next;
    } v;
};

struct J4InflateCodes {
    int mode;
    J4Uint len;
    union {
        struct {
            J4Huft *tree;
            J4Uint need;
        } code;
        struct {
            J4Uint get;
            J4Uint dist;
        } copy;
        J4Uint lit;
    } sub;
    J4Byte lbits;
    J4Byte dbits;
    J4Huft *ltree;
    J4Huft *dtree;
};

extern J4Uint g_54eca0[32];
extern J4Uint g_54ed20[32];
extern J4Uint g_54eda0[30];
extern J4Uint g_54ee18[30];
extern J4Huft g_5d4158[530];
extern J4Uint g_5d51ec;
extern J4Uint g_5d51e8;
extern J4Huft *g_5d4154;
extern J4Huft *g_5d4150;
extern int g_5d51f0;
extern char str_zlib_version[6];
