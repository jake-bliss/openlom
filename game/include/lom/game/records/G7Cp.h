#pragma once
struct __attribute__((aligned(8))) G7Cp {
    char p[0x520];
    char lom_gap_0[804]; G7Blk blk;
    int pad[2];
    char lom_gap_1[8]; unsigned t5cc;
    char lom_gap_2[4]; int a5d0;
    char lom_gap_3[4]; unsigned t5d4;
    char lom_gap_4[4]; int v5d8;
    char lom_gap_5[4]; unsigned t5dc;
    char lom_gap_6[4]; int v5e0;
    int f4b2390(G7Blk *src);
    int net_receive_chat(int *p);
    void ui_show_chat_message(int a, int b, char *c);
    int f483c50(int pl) __asm__("__ZN5G5GsI22net_player_stat_483c50Ei");
};
