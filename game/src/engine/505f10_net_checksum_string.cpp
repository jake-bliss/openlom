#include "../../include/lom/unit.h"
extern int exe_checksum;
extern int script_checksum;
extern char net_checksum_text[];
void __stdcall g11_505f30(char *buf, int a, int b) __asm__("__Z19net_format_checksumPcii");
char *net_checksum_string()
{
    g11_505f30(net_checksum_text, script_checksum, exe_checksum);
    return net_checksum_text;
}
