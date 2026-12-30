#pragma once

struct G7Vt : G7V {
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
};

struct G7Ow {
    char p[0x4b2c];
    G7Vt *o;
    int f4b4560();
    int net_close();
    int net_request_leader(int a);
};
