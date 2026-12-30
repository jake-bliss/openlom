#include "../../include/lom/unit.h"
void f4fd710() __asm__("__Z20app_construct_globalv");
void f4fd720() __asm__("__Z19app_register_atexitv");
void app_static_init()
{
    f4fd710();
    f4fd720();
}
