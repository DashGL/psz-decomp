// FUN_0208ee28 - readable. matched: src/arm9/FUN_0208ee28.c
/* Allocate and construct a 56-byte StageSwitch object with the supplied initialization record. */
#include <psz_net.h>

StageSwitch *StageSwitch_Create(void *init_rec)
{
    StageSwitch *sw = psz_new(STAGE_SWITCH_OBJ_SIZE);

    if (sw)
        sw = StageSwitch_Ctor(sw, init_rec);
    return sw;
}
