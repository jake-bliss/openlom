#pragma once

#ifdef __LP64__
typedef long lom_iptr;
#else
typedef int lom_iptr;
#endif

struct WinTv {
    unsigned f0;
    char lom_gap_0[4];
    lom_iptr f4;
};

struct WinRec;

struct WinHead {
    union {
        lom_iptr f00;
        WinRec *next;
    };
    unsigned f04;
    int f08;
    WinTv f0c[6];
    int f3c;
    int f40;
    int f44;
    int f48;
    lom_iptr f4c;
    int f50;
    int f54;
};

struct WinRec : WinHead {
    char f58[64];
    lom_iptr f78;
    int f7c;
    void dialog_close(int) __asm__("__ZN5G5Win12dialog_closeEi");
    int dialog_contains_child(unsigned) __asm__("__ZN5G6Win21dialog_contains_childEj");
    void dialog_set_focus_item(int) __asm__("__ZN5G6Win21dialog_set_focus_itemEi");
    int dialog_has_items() __asm__("__ZN4G5Ui16dialog_has_itemsEv");
    void dialog_allocate_items(int) __asm__("__ZN4G5Ui21dialog_allocate_itemsEi");
};

#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(WinTv) == 16 && __builtin_offsetof(WinTv, f4) == 8, "");
static_assert(__builtin_offsetof(WinHead, f00) == 0 && __builtin_offsetof(WinHead, f04) == 8 && __builtin_offsetof(WinHead, f08) == 12, "");
static_assert(__builtin_offsetof(WinHead, f0c) == 16, "");
static_assert(__builtin_offsetof(WinHead, f3c) == 112 && __builtin_offsetof(WinHead, f40) == 116, "");
static_assert(__builtin_offsetof(WinHead, f44) == 120 && __builtin_offsetof(WinHead, f48) == 124, "");
static_assert(__builtin_offsetof(WinHead, f4c) == 128 && __builtin_offsetof(WinHead, f50) == 136 && __builtin_offsetof(WinHead, f54) == 140, "");
static_assert(sizeof(WinHead) == 144, "");
static_assert(__builtin_offsetof(WinRec, f58) == 144 && __builtin_offsetof(WinRec, f78) == 208 && __builtin_offsetof(WinRec, f7c) == 216, "");
static_assert(sizeof(WinRec) == 0xe0, "");
#pragma clang diagnostic pop
#endif
