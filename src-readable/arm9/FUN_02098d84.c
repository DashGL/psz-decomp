// FUN_02098d84 - readable. matched: src/arm9/FUN_02098d84.c
/* Decode an unaligned 32-bit big-endian unsigned integer from four consecutive bytes. */
#include <psz_ui_v5.h>

u32 NpcNet_ReadBe32(const u8 *bytes)
{
    return UI_READ_BE32(bytes);
}
