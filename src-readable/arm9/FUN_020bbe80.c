// FUN_020bbe80 - readable. matched: src/arm9/FUN_020bbe80.c
/* Read and invert active-low DS keypad and extended button registers. */
#include <psz_engine.h>

u16 Pad_ReadHardwareKeys(void)
{
    return ENGINE_READ_HARDWARE_KEYS();
}
