// FUN_020036fc - readable. matched: src/arm9/FUN_020036fc.c
/* Write count bytes to a FILE stream via fwrite, returning stream on full write or NULL. */
#include <psz_sdk_arm_v3.h>

void *MSL_StreamWrite(void *stream, const void *buf, u32 count)
{
    if (MSL_FWrite(buf, 1, count, stream) != count)
        stream = 0;
    return stream;
}
