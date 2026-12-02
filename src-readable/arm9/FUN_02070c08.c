// FUN_02070c08 - readable. matched: src/arm9/FUN_02070c08.c
/* Read a resource payload into a 16-byte aligned buffer, parse it, and bind it to channel 5. */
#include <psz_gameplay_v4.h>

void FieldResObj_LoadFromSource(FieldResObj *res_obj, void *source)
{
    s32 byte_len = Gp4_ResSourceGetSize(source);

    if (byte_len != FIELD_RES_INVALID_SIZE) {
        if (res_obj->raw_buf) {
            Gp4_HeapFreeBlock(res_obj->allocator, res_obj->raw_buf);
            res_obj->raw_buf = 0;
        }
        res_obj->raw_buf = Gp4_HeapAllocAligned(res_obj->allocator, byte_len, FIELD_RES_ALIGN);
        Gp4_ResSourceRead(source, res_obj->raw_buf);
        res_obj->parsed_res = Gp4_ResParseBuffer(res_obj->raw_buf);
    }
    Gp4_ResBindChannel(*res_obj->parsed_res, FIELD_RES_BIND_CHANNEL);
}
