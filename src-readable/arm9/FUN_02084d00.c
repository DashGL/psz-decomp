// FUN_02084d00 - readable. matched: src/arm9/FUN_02084d00.c
/* Return 1 when the player slot resolved from cfg matches the local session slot. */
#include <psz_save.h>

s32 GameConfig_IsLocalPlayerContext(GameConfig *cfg)
{
    s32 local_slot = NetSession_GetLocalSlot();
    s32 ctx_slot = GameConfig_FindPlayerSlot(cfg);

    return ctx_slot == local_slot;
}
