#include "../../include/lom/unit.h"
struct M { ~M() __asm__("__lom_thisret___ZN5G10Fp15free_ptr_4f56c0Ev"); };
struct B { ~B() {} virtual void scalar_dtor_slot(unsigned lom_fl) { this->~B(); if (lom_fl & 1) lom_free_this(this); } int x; char lom_gap_0[4]; int y; char lom_gap_1[4]; int  z; };
struct D : B { char lom_gap_0[4]; M m; ~D(); void close() __asm__("__ZN5G10Fr15imp_record_freeEv");  virtual void scalar_dtor_slot(unsigned lom_fl) override { this->~D(); if (lom_fl & 1) lom_free_this(this); } };
D::~D()
{
    if (x >= 0) close();
}
