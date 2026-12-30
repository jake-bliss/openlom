#pragma once
struct G6Buf {
    char *p;
    int cap;
    void string_buffer_set(const char *src, int n);
    void string_buffer_copy_out(char *dst, int n);
};
