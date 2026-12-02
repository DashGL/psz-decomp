// FUN_0209e0f0 - readable. matched: src/arm9/FUN_0209e0f0.c
/* Return the cached voice bank clip buffer if ready, or start an asynchronous ZARC read for the requested clip. */
#include <psz_ui_v5.h>

void *VoiceBank_RequestClipAsync(VoiceBankPlayer *player, s32 group_idx, s32 clip_idx)
{
    if (player->zarc) {
        s32 clip_key = (group_idx << VOICE_BANK_GROUP_SHIFT) | clip_idx;
        if (player->loaded_key == clip_key) {
            if (!player->loading)
                return player->clip_buf;
        } else {
            VoiceBankOffsetTable table;
            s32 base_entry;

            player->loading = 0;
            table = g_VoiceBankGroupOffsets;
            base_entry = table.offsets[group_idx];
            if (ZARC_GetEntrySize(player->zarc, clip_idx + base_entry) > 0) {
                VoiceBank_ReadZarcAsync(player->zarc, clip_idx + base_entry, player->clip_buf, VoiceBank_OnAsyncReadDone);
                player->loaded_key = clip_key;
                player->loading = 1;
            }
        }
    }
    return 0;
}
