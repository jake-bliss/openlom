#pragma once

struct ListA {
    NodeA_2 *head;
    NodeA_2 *pool;
    int cnt;
    int mode;
    void move_alarm_list_free();
    int move_alarm_list_insert(NodeA_2 *src, int at);
    int move_alarm_list_cancel(int id);
    NodeA_2 * move_alarm_node_alloc();
    void f40d760(NodeA_2 *n);
    void f40d770(GameScript *vm, int v);
    int move_alarm_list_load(int *fp);
    int move_alarm_list_save(int *fp);
    void discover_alarm_list_free();
    int discover_alarm_list_insert(G1CNodeB *src, int at);
    int discover_alarm_list_cancel(int id);
    G1CNodeB * discover_alarm_node_alloc();
    void f40e220();
    void f40e250(void *param, int id);
    int discover_alarm_list_load(int *fp);
    int discover_alarm_list_save(int *fp);
};

struct Mis {
    int fx;
    ScriptValue v0;
    ScriptValue v1;
    ScriptValue v2;
    ScriptValue v3;
    int fi;
    int f28;
    int f2c;
    int f30;
    void init();   
};

struct Mount {
    ScriptValue a;
    ScriptValue b;
    ScriptValue c;
    int a18;
    int a1c;
    int a20;
    int a24;
    int a28;
    int a2c;
    Mount * mount_type_ctor();
};

struct Mp2 {
    unsigned char base_Map[2108];
    int f4a6ff0(int a, int b, int c);
};

struct Mus {
    G7Ifc *s;
    void *fp;
    void snd_stream_close();
    int snd_stream_open_wav(char *name);
    int snd_stream_start_file(char *name, int a);
};
