// FUN_020bf30c - readable. matched: src/arm9/FUN_020bf30c.c
/* Release a ColPayload's shape storage pair and mark its handle invalid (0xffffffff). */
#include <psz_engine_ext.h>

void ColPayload_Invalidate(ColPayload *rec)
{
    ColStorage_Release(&rec->storage);
    rec->handle = COL_HANDLE_INVALID;
}
