// FUN_02070b44 - readable. matched: src/arm9/FUN_02070b44.c
/* Destruct a field resource object by freeing its raw buffer and deleting its allocator. */
#include <psz_gameplay_v4.h>

FieldResObj *FieldResObj_Dtor(FieldResObj *res_obj)
{
    res_obj->vtable = g_FieldResObjVtbl;
    if (res_obj->raw_buf) {
        Gp4_HeapFreeBlock(res_obj->allocator, res_obj->raw_buf);
        res_obj->raw_buf = 0;
    }
    GP4_VTBL_DELETE(res_obj->allocator);
    return res_obj;
}
