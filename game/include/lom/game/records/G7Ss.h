struct G7Ss {
    G7Ds2 *b;
    void *fp;
    int st;
    int p0c;
    unsigned f10, f14, f18;
    int f1c;
    int p20;
    int f24, f28;
    char padz[0x12c - 0x2c];
    void snd_stream_close();
    void f4b3c50();
    void f4b3990();
};
