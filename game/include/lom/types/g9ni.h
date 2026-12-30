#pragma once

struct G9Ni {
    int i0, i4, i8, ic;
    void *h10;
    void *i14;
    int i18, i1c, i20;
    void *h24;
    G9F7 p28;
    G9F3 p2c;
    G9F0 p30, p34;
    G9F3 p38, p3c;
    G9F0 p40, p44;
    G9F1 p48;
    G9F0 p4c;
    G9F3 p50;
    G9F2 p54;
    G9F0 p58, p5c, p60, p64, p68, p6c, p70;
    G9FII p74;
    G9Ni *f4eab10();
    int f4eab70(void *hwnd, int a, int b, int c);
    int f4ead10();
    int net_sigs_load_procs();
    int net_sigs_unload();
    void net_sigs_game_close();
    int net_sigs_poll_connect_status();
    int net_sigs_receive_tcp(char *buf, int n, int *out);
    int f4eb210(int a, int b, int c);
    void f4eb500(int a, int b);
    int net_sigs_connection_status();
    int net_sigs_player_count();
    int f4eb280();
    int net_sigs_my_player_number();
    int net_sigs_player_name(char *dst, unsigned n, int id);
    int net_sigs_wait_new_game_ack();
    void f4eacf0();
    int net_sigs_end_monitor_thread(void **ph);
};
