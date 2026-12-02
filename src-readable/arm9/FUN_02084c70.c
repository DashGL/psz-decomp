// FUN_02084c70 - readable. matched: src/arm9/FUN_02084c70.c
/* Query the local player's session slot index through NetSession. */
#include <psz_save.h>

s32 GameConfig_GetLocalPlayerSlot(GameConfig *cfg)
{
    return NetSession_GetLocalSlot();
}
