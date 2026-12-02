// FUN_02047930 - readable. matched: src/arm9/FUN_02047930.c
/* Stop and invalidate a sound effect node's active audio handle if valid. */
#include <psz_stage_v2.h>

void FxSoundNode_StopHandle(FxNodeBaseV2 *node)
{
    s32 snd_handle = node->sound_handle;
    if (snd_handle != STAGE_V2_HANDLE_NONE) {
        SoundMgr_StopHandle(SoundMgr_GetInstance(), snd_handle);
        node->sound_handle = STAGE_V2_HANDLE_NONE;
    }
}
