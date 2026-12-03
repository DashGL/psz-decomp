// FUN_02000f1c - readable. matched: src/arm9/FUN_02000f1c.c
/* Reset a stdio stream's active buffer cursor, available length, and synced file position. */
#include <psz_sdk_arm_v3.h>

void MSL_PrepFileBuffer(MslBufferFile *file)
{
    u32 buf_size;

    MSL_BUF_PTR(file) = MSL_BUF_START(file);
    buf_size = MSL_BUF_SIZE(file);
    MSL_BUF_LEN(file) = buf_size;
    MSL_BUF_LEN(file) = buf_size - (MSL_BUF_POSITION(file) & MSL_BUF_ALIGN(file));
    MSL_BUF_POS_SYNC(file) = MSL_BUF_POSITION(file);
}
