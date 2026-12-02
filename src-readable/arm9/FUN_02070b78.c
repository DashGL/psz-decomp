// FUN_02070b78 - readable. matched: src/arm9/FUN_02070b78.c
/* Deleting destructor for a field resource object: release buffer, allocator, and self. */
#include <psz_gameplay_v4.h>

FieldResObj *FieldResObj_Delete(FieldResObj *res_obj)
{
    void *buf;
    Gp4VtblObj *alloc;

    res_obj->vtable = g_FieldResObjVtbl;
    buf = res_obj->raw_buf;
    if (buf) {
        Gp4_HeapFreeBlock(res_obj->allocator, buf);
        res_obj->raw_buf = 0;
    }
    alloc = res_obj->allocator;
    GP4_VTBL_DELETE_PTR(alloc, res_obj->allocator);
    psz_delete(res_obj);
    return res_obj;
}
