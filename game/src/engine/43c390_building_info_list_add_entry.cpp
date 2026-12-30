extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
extern int building_info_memory_bytes;
struct __attribute__((aligned(8))) Rec58t {
    int d0[9];
    char lom_gap_0[36]; short s24; short  s26;
    int d28[12];
    Rec58t(const Rec58t &o)
    {
        building_info_memory_bytes += 0x58;
#ifdef __LP64__
        __builtin_memcpy(this, &o, sizeof(*this));
#else
        for (int i = 0; i < 22; i++)
            d0[i] = o.d0[i];
#endif
    }
    ~Rec58t() { building_info_memory_bytes -= 0x58; }
char lom_gap_1[12]; };
struct Add58 {
    int add(Rec58t *s) __asm__("__ZN9Rec58cArr25building_info_list_appendEPK6Rec58c");
    int building_info_list_add_entry(const Rec58t *s, int unused);
};
int Add58::building_info_list_add_entry(const Rec58t *s, int unused)
{
    Rec58t t(*s);
    t.s26 = t.s24;
    if (add(&t) < 0)
        return 0;
    return 1;
}
