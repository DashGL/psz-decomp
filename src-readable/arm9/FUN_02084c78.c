// FUN_02084c78 - readable. matched: src/arm9/FUN_02084c78.c
/* Query the host player's session slot index through NetSession. */
#include <psz_save.h>

s32 GameConfig_GetHostPlayerSlot(GameConfig *cfg)
{
    return NetSession_GetHostSlot();
}
