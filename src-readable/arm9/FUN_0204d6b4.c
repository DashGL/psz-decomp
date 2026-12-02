// FUN_0204d6b4 - readable. matched: src/arm9/FUN_0204d6b4.c
/* Invoke virtual destructor slot 1 on a polymorphic object if its pointer is non-null. */
#include <psz_stage_ext.h>

void VirtualObj_DestroySlot1(VirtualDestroyable *target_obj)
{
    if (target_obj)
        if (target_obj) {
            VirtualDtorFn *vtable_ptr = target_obj->vtable;
            vtable_ptr[1](target_obj);
        }
}
