#pragma once

struct Net : SNet {
    unsigned char pad398[336];
    void f44a000(int);
    void f44a030(char *);
    void f4b6870();
    void f4b7870();
    void f4b7940(int);
    void f4b7b90(int);
    lom_iptr net_game_name_at(int);
    void net_add_provider_name(int);
    int net_add_game_name(char *);
    void net_interface_cleanup();
    char * net_provider_name_at(int);
    char * net_computer_name_at(int);
};

struct __attribute__((aligned(8))) G8N3 {
    unsigned char base000[4];
    char lom_gap_0[4]; char field004[252];
    char lom_gap_1[12]; int field100;
    char field104[652];
    int cur;
    void f4b7f90();
};

struct G8Rm {
    unsigned char base000[143564];
    unsigned char pad230cc[472];
    int f232a4;
    int f48a400();
};

struct G8Z2 {
    void net_handle_checksum_packet(int *);
};
