#pragma once

struct G1BNodeA {
    int w[17];
    char lom_gap_0[12]; G1BNodeA *next;
    int idx;
    G1BNodeA();
    ~G1BNodeA();
    void f40b0e0(void *vm);
    int f40b180(int *fp);
    int tick_alarm_node_read(int *fp);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G1BListA.h"

struct G1BNodeB {
    int w[22];
    G1BNodeB *next;
    int idx;
    G1BNodeB();
    ~G1BNodeB();
    void f40bb40(void *vm);
    int turn_alarm_node_write(int *fp);
    int turn_alarm_node_read(int *fp);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G1BListB.h"

struct G1BNodeC {
    int w[26];
    int idx;
    G1BNodeC *next;
    G1BNodeC();
    ~G1BNodeC();
    int event_alarm_node_write(int *fp);
    int event_alarm_node_read(int *fp);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#include "../records/G1BListC_2.h"
#include "../records/G1BGs.h"
