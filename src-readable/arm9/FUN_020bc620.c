// FUN_020bc620 - readable. matched: src/arm9/FUN_020bc620.c
/* Convert a Q20.12 fixed-point value to an integer by arithmetic right shift. */
#include <psz_engine.h>

s32 Fx32_ToIntFloor(const fx32 *val_ptr)
{
    return *val_ptr >> FX32_SHIFT;
}
