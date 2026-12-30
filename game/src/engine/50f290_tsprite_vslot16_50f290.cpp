#define LOM_BIND_0 __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5Cls506vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN7Holder66vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5Cls506vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN5Cls506vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN5Cls507vslot10El")
#define LOM_BIND_11 __asm__("__ZN5Cls507vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5Cls507vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5Cls507vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5Cls507vslot15Ev")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5Cls507vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
extern VmQ *game_script_vm;
struct Sp60 : Entity {
    int f4fd4b0(int *out) __asm__("__ZN7Holder67vslot16EPi");
};
struct Cls50 : Sp60 {
    virtual int vslot16(int *out);
};
int Cls50::vslot16(int *out)
{LOM_UNSHIFTED("src/eng/50f290_tsprite_vslot16_50f290.cpp: view parted base: T:Sp60@src/eng/50f290_tsprite_vslot16_50f290.cpp + 0x0 as T:Entity@src/eng/50f290_tsprite_vslot16_50f290.cpp");
    int r[5];
    int c1, c2, c3, c4, c5;
    int fx;
    float fl;
    int *dst = out;
    f4fd4b0(out);
    if ((char)map_terrain_sprite_delta_proc != 6 || (map_terrain_sprite_delta_proc & 0x100))
        return 0;
    {
        VmQ *vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, ((Entity *)this)->id);
    }
    game_script_vm->f4d05e0(map_terrain_sprite_delta_proc, LOM_GPAY(tsprite_delta_proc_data));
    VmQ *vm = game_script_vm;
    ScriptValue v = vm_pop_raise(vm);
    if (script_value_decode(&v, &fx, &c5, &fl) == 0) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    v = vm_pop_raise(vm);
    if (script_value_decode(&v, &fx, &c4, &fl) == 0) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    v = vm_pop_raise(vm);
    if (script_value_decode(&v, &fx, &c3, &fl) == 0) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    v = vm->pop();
    if (script_value_decode(&v, &fx, &c2, &fl) == 0) {
        vm->throw_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    v = vm->pop();
    if (script_value_decode(&v, &fx, (int *)&out, &fl) == 0) {
        vm->throw_error(0xe);
        return 0;
    }
    dst[0] = *(volatile int *)&out;
    dst[1] = c2;
    dst[2] = c3;
    dst[3] = c4;
    dst[4] = c5;
    if (((ObjSlot16 *)PF(this, Entity *, 176)) != 0) {
        if (((ObjSlot16 *)PF(this, Entity *, 176))->slot16(r)) {
            for (int i = 0; i < 5; i++)
                dst[i] += r[i];
        }
    }
    return 1;
}

__asm__(".weak_definition __ZTV5Cls50");
