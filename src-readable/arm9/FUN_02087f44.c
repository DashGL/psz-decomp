// FUN_02087f44 - readable. matched: src/arm9/FUN_02087f44.c
/* Identity passthrough returning slot_val unchanged. */
#include <psz_save.h>

u32 SaveSlotView_Identity(u32 slot_val, u32 unused_arg)
{
    return slot_val;
}
