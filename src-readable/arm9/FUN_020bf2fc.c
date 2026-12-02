// FUN_020bf2fc - readable. matched: src/arm9/FUN_020bf2fc.c
/* Release the shape storage pair inside a ColPayload and return the payload pointer. */
#include <psz_engine_ext.h>

ColPayload *ColPayload_ResetStorage(ColPayload *rec)
{
    ColStorage_Release(&rec->storage);
    return rec;
}
